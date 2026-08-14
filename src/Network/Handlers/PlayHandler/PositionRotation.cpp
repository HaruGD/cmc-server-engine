#include "PlayHandler.hpp"

#include "Network/Packet/PacketReader.hpp"
#include "Network/Session/Session.hpp"
#include "Entity/Player/Player.hpp"

void PlayHandler::handlePosition(std::shared_ptr<Session> session, PacketReader& reader) {
	Player* player = session->getPlayer();

	const double x = reader.readDouble();
	const double y = reader.readDouble();
	const double z = reader.readDouble();
	const bool onGround = reader.readBoolean();

	if (!std::isfinite(x) || !std::isfinite(y) || !std::isfinite(z)) {
		session->onDisconnect();
		return;
	}

	int32_t oldChunkX = player->getPos().chunkX;
	int32_t oldChunkZ = player->getPos().chunkZ;

	player->setPosition(x, y, z);
	player->setOnGround(onGround);

	int32_t newChunkX = player->getPos().chunkX;
	int32_t newChunkZ = player->getPos().chunkZ;

	//Logger::logInfo("Pos Packet receive", "PosRo");

	if (oldChunkX != newChunkX || oldChunkZ != newChunkZ) {
		//Logger::logInfo("update chunk pos", "ChunkPosUpdate");

		auto* world = player->getWorld();

		//Logger::logInfo("Before ChunkManager", "PosRo");
		world->getChunkManager()
			.updatePlayerLoadArea(player);
		//Logger::logInfo("After ChunkManager", "PosRo");

		//Logger::logInfo("Before ChunkViewManager", "PosRo");
		world->getChunkViewManager()
			.updatePlayerView(player);
		//Logger::logInfo("After ChunkViewManager", "PosRo");
	}

	//Logger::logInfo("Pos Packet receive", "Pos");

}

void PlayHandler::handlePositionRotation(std::shared_ptr<Session> session, PacketReader& reader) {
	Player* player = session->getPlayer();

	const double x = reader.readDouble();
	const double y = reader.readDouble();
	const double z = reader.readDouble();
	const double yaw = reader.readFloat();
	const double pitch = reader.readFloat();
	const bool onGround = reader.readBoolean();

	if (!std::isfinite(x) || !std::isfinite(y) || !std::isfinite(z) || !std::isfinite(yaw) || !std::isfinite(pitch)) {
		session->onDisconnect();
		return;
	}

	int32_t oldChunkX = player->getPos().chunkX;
	int32_t oldChunkZ = player->getPos().chunkZ;

	player->setPosition(x, y, z);
	player->setRotation(yaw, pitch);
	player->setOnGround(onGround);

	int32_t newChunkX = player->getPos().chunkX;
	int32_t newChunkZ = player->getPos().chunkZ;

	//Logger::logInfo("Pos Packet receive", "PosRo");

	if (oldChunkX != newChunkX || oldChunkZ != newChunkZ) {
		//Logger::logInfo("update chunk pos", "ChunkPosUpdate");

		auto* world = player->getWorld();

		//Logger::logInfo("Before ChunkManager", "PosRo");
		world->getChunkManager()
			.updatePlayerLoadArea(player);
		//Logger::logInfo("After ChunkManager", "PosRo");

		//Logger::logInfo("Before ChunkViewManager", "PosRo");
		world->getChunkViewManager()
			.updatePlayerView(player);
		//Logger::logInfo("After ChunkViewManager", "PosRo");
	}
}

void PlayHandler::handleRotation(std::shared_ptr<Session> session, PacketReader& reader) {
	Player* player = session->getPlayer();

	const double yaw = reader.readFloat();
	const double pitch = reader.readFloat();
	const bool onGround = reader.readBoolean();

	if (!std::isfinite(yaw) || !std::isfinite(pitch)) {
		session->onDisconnect();
		return;
	}

	player->setRotation(yaw, pitch);
	player->setOnGround(onGround);
}
