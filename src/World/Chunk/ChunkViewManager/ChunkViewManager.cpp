#include "ChunkViewManager.hpp"
#include "Entity/Player/Player.hpp"
#include "Service/ServiceContainer.hpp"
#include "Network/Session/Session.hpp"
#include "World/Chunk/ChunkManager/ChunkManager.hpp"
#include "World/Chunk/ChunkSerializer/ChunkSerializer.hpp"
#include "Network/Protocol/Factory/PacketFactory.hpp"
#include "Logger/Logger.hpp"

void ChunkViewManager::updatePlayerView(Player* player) {
	if (!player) {
		return;
	}

	Session* session = player->getSession();

	if (!session) {
		return;
	}

	auto config = ServiceContainer::getServerConfig();

	int32_t chunkX = player->getPos().chunkX;
	int32_t chunkZ = player->getPos().chunkZ;
	
	int32_t viewDistance = player->getViewDistance();

	if (viewDistance > config.maxViewDistance) {
		viewDistance = config.maxViewDistance;
	}

	int radius = viewDistance + 1;

	auto it = m_playerViews.find(player->getEntityId());

	if (it == m_playerViews.end()) {
		session->sendPacket(
			PlayPacketFactory::createSetChunkCacheCenter(
				chunkX,
				chunkZ
			)
		);

		//Logger::logInfo("ChunkView start", "ChunkView");

		int32_t sentCount = 0;

		for (int x = chunkX - radius; x <= chunkX + radius; ++x) {
			for (int z = chunkZ - radius; z <= chunkZ + radius; ++z) {
				if (!contains(chunkX, chunkZ, viewDistance, x, z)) {
					continue;
				}

				Chunk* chunk = player->getWorld()->getChunkManager().getChunk(x, z);

				if (!chunk) {
					//Logger::logInfo("chunk nullptr", "ChunkView");
					continue;
				}

				//Logger::logInfo("sending chunk", "ChunkView");

				if (sentCount == 0) {
					session->sendPacket(
						PlayPacketFactory::createChunkBatchStart()
					);
				}

				auto chunkPacket = PlayPacketFactory::createChunkDataAndUpdateLight(ChunkSerializer::serialize(*chunk));

				session->sendPacket(
					chunkPacket
				);

				++sentCount;
			}
		}

		//Logger::logInfo(
		//	"sentCount = " + std::to_string(sentCount),
		//	"ChunkView"
		//);

		if (sentCount > 0) {
			session->sendPacket(
				PlayPacketFactory::createChunkBatchFinished(sentCount)
			);
		}
	}
	else {
		const auto oldState = it->second;

		int32_t oldX = oldState.chunkX;
		int32_t oldZ = oldState.chunkZ;
		int32_t oldViewDistance = oldState.viewDistance;

		if (oldX != chunkX || oldZ != chunkZ) {
			session->sendPacket(
				PlayPacketFactory::createSetChunkCacheCenter(
					chunkX,
					chunkZ
				)
			);
		}

		int32_t oldRadius = oldViewDistance + 1;

		for (int x = oldX - oldRadius; x <= oldX + oldRadius; ++x) {
			for (int z = oldZ - oldRadius; z <= oldZ + oldRadius; ++z) {
				bool oldContains =
					contains(
						oldX,
						oldZ,
						oldViewDistance,
						x,
						z
					);

				if (!oldContains) {
					continue;
				}

				bool newContains =
					contains(
						chunkX,
						chunkZ,
						viewDistance,
						x,
						z
					);

				if (!newContains) {
					session->sendPacket(
						PlayPacketFactory::createForgetLevelChunk(x, z)
					);
				}
			}
		}

		int32_t newRadius = viewDistance + 1;

		int32_t sentCount = 0;

		session->sendPacket(
			PlayPacketFactory::createChunkBatchStart()
		);

		for (int32_t x = chunkX - newRadius; x <= chunkX + newRadius; ++x) {
			for (int32_t z = chunkZ - newRadius; z <= chunkZ + newRadius; ++z) {
				bool newContains =
					contains(
						chunkX,
						chunkZ,
						viewDistance,
						x,
						z
					);

				if (!newContains) {
					continue;
				}

				bool oldContains =
					contains(
						oldX,
						oldZ,
						oldViewDistance,
						x,
						z
					);

				if (oldContains) {
					continue;
				}

				Chunk* chunk = player->getWorld()->getChunkManager().getChunk(x, z);

				if (!chunk) {
					continue;
				}

				auto chunkPacket = PlayPacketFactory::createChunkDataAndUpdateLight(ChunkSerializer::serialize(*chunk));

				session->sendPacket(
					chunkPacket
				);

				++sentCount;
			}
		}

		session->sendPacket(
			PlayPacketFactory::createChunkBatchFinished(sentCount)
		);
	}

	m_playerViews.insert_or_assign(
		player->getEntityId(),
		PlayerViewState{
			chunkX,
			chunkZ,
			viewDistance
		}
	);
}

bool ChunkViewManager::contains(
	int32_t centerX,
	int32_t centerZ,
	int32_t viewDistance,
	int32_t chunkX,
	int32_t chunkZ)
{
	constexpr int32_t buffer = 2;

	int64_t dx = std::max<int64_t>(
		0,
		std::llabs(
			static_cast<int64_t>(chunkX) - centerX
		) - buffer
	);

	int64_t dz = std::max<int64_t>(
		0,
		std::llabs(
			static_cast<int64_t>(chunkZ) - centerZ
		) - buffer
	);

	return dx * dx + dz * dz <
		static_cast<int64_t>(viewDistance) * viewDistance;
}

void ChunkViewManager::removePlayer(Player* player) {
	if (!player) {
		return;
	}

	m_playerViews.erase(player->getEntityId());
}
//Commit