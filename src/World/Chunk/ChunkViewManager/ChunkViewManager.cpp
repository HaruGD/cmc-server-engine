#include "ChunkViewManager.hpp"
#include "Entity/Player/Player.hpp"
#include "Service/ServiceContainer.hpp"
#include "Network/Session/Session.hpp"
#include "World/Chunk/ChunkManager/ChunkManager.hpp"
#include "World/Chunk/ChunkSerializer/ChunkSerializer.hpp"
#include "Network/Protocol/Factory/PacketFactory.hpp"
#include "Logger/Logger.hpp"
#include <chrono>

uint64_t ChunkViewManager::makeKey(int32_t x, int32_t z) {
	return
		(static_cast<uint64_t>(
			static_cast<uint32_t>(x)
			) << 32) |
		static_cast<uint32_t>(z);
}

std::pair<int32_t, int32_t> ChunkViewManager::unpackKey(uint64_t key) {
	return {
		static_cast<int32_t>(key >> 32),
		static_cast<int32_t>(key & 0xFFFFFFFFU)
	};
}

std::unordered_set<uint64_t> ChunkViewManager::calculateRequiredChunks(int32_t centerX, int32_t centerZ, int32_t viewDistance) {
	std::unordered_set<uint64_t> result;

	const int32_t radius = viewDistance + 1;

	for (int32_t x = centerX - radius; x <= centerX + radius; ++x) {
		for (int32_t z = centerZ - radius; z <= centerZ + radius; ++z) {

			constexpr int32_t buffer = 2;

			int64_t dx = std::max<int64_t>(
				0,
				std::llabs(
					static_cast<int64_t>(x) - centerX
				) - buffer
			);

			int64_t dz = std::max<int64_t>(
				0,
				std::llabs(
					static_cast<int64_t>(z) - centerZ
				) - buffer
			);

			if (dx * dx + dz * dz >=
				static_cast<int64_t>(viewDistance) * viewDistance)
			{
				continue;
			}

			result.insert(makeKey(x, z));
		}
	}

	return result;
}

void ChunkViewManager::updatePlayerView(Player* player) {
	if (!player) {
		return;
	}

	Session* session = player->getSession();

	if (!session) {
		return;
	}

	auto config = ServiceContainer::getServerConfig();

	int32_t centerX = player->getPos().chunkX;
	int32_t centerZ = player->getPos().chunkZ;

	int32_t viewDistance = player->getViewDistance();

	if (viewDistance > config.maxViewDistance) {
		viewDistance = config.maxViewDistance;
	}

	auto playerIt = m_playerViews.find(player->getEntityId());
	bool firstUpdate = playerIt == m_playerViews.end();

	auto& state = m_playerViews[player->getEntityId()];

	bool centerChanged =
		firstUpdate ||
		state.chunkX != centerX ||
		state.chunkZ != centerZ;

	if (centerChanged) {
		session->sendPacket(
			PlayPacketFactory::createSetChunkCacheCenter(
				centerX,
				centerZ
			)
		);
	}

	state.chunkX = centerX;
	state.chunkZ = centerZ;
	state.viewDistance = viewDistance;

	auto requiredChunks =
		calculateRequiredChunks(
			centerX,
			centerZ,
			viewDistance
		);

	std::vector<uint64_t> chunksToForget;

	for (uint64_t key : state.sentChunks) {
		if (!requiredChunks.contains(key)) {
			chunksToForget.push_back(key);
		}
	}

	for (uint64_t key : chunksToForget) {
		auto [x, z] = unpackKey(key);

		session->sendPacket(
			PlayPacketFactory::createForgetLevelChunk(
				x,
				z
			)
		);

		state.sentChunks.erase(key);
	}

	int32_t sentCount = 0;

	constexpr int32_t MAX_CHUNKS_PER_TICK = 32;

	for (uint64_t key : requiredChunks) {
		if (sentCount >= MAX_CHUNKS_PER_TICK) {
			break;
		}

		if (state.sentChunks.contains(key) || state.pendingChunks.contains(key)) {
			continue;
		}

		auto [x, z] = unpackKey(key);

		Chunk* chunk =
			player->getWorld()
			->getChunkManager()
			.getChunk(x, z);

		if (!chunk) {
			player->getWorld()
				->getChunkManager()
				.requestChunkLoad(x, z);

			continue;
		}

		if (sentCount == 0) {
			session->sendPacket(
				PlayPacketFactory::createChunkBatchStart()
			);
		}

		auto snapshot = ChunkSnapshotGenerator::generate(*chunk);

		m_chunkSendWorker.requestSend({
			.playerId = player->getEntityId(),
			.x = x,
			.z = z,
			.session = session->shared_from_this(),
			.snapshot = std::move(snapshot)
		});

		//std::cout << "request send chunk" << std::endl;

		state.pendingChunks.insert(key);
		++sentCount;
	}

	if (sentCount > 0) {
		session->sendPacket(
			PlayPacketFactory::
			createChunkBatchFinished(sentCount)
		);
	}
}

void ChunkViewManager::removePlayer(Player* player) {
	if (!player) {
		return;
	}

	m_playerViews.erase(player->getEntityId());
}

void ChunkViewManager::processSendResults() {
	ChunkSendResult result;

	while (m_chunkSendWorker.tryGetResult(result)) {
		auto it = m_playerViews.find(result.playerId);

		if (it == m_playerViews.end()) {
			continue;
		}

		auto& state = it->second;
		uint64_t key = makeKey(result.x, result.z);

		state.pendingChunks.erase(key);

		if (result.success) {
			state.sentChunks.insert(key);
		}
	}
}

void ChunkViewManager::tick() {
	processSendResults();
}

void ChunkViewManager::start() {
	m_chunkSendWorker.start();
}