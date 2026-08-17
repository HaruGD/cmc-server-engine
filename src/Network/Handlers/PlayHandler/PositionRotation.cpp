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

	if (oldChunkX != newChunkX || oldChunkZ != newChunkZ) {
		auto* world = player->getWorld();

		world->getChunkManager().updatePlayerLoadArea(player);
	}
}

void PlayHandler::handlePositionRotation(std::shared_ptr<Session> session, PacketReader& reader) {
	Player* player = session->getPlayer();

	const double x = reader.readDouble();
	const double y = reader.readDouble();
	const double z = reader.readDouble();
	float yaw = reader.readFloat();
	float pitch = reader.readFloat();
	const bool onGround = reader.readBoolean();

	if (!std::isfinite(x) || !std::isfinite(y) || !std::isfinite(z) || !std::isfinite(yaw) || !std::isfinite(pitch)) {
		session->onDisconnect();
		return;
	}

	pitch = std::clamp(pitch, -90.0f, 90.0f);
	yaw = std::fmod(yaw, 360.0f);

	int32_t oldChunkX = player->getPos().chunkX;
	int32_t oldChunkZ = player->getPos().chunkZ;

	player->setPosition(x, y, z);
	player->setRotation(yaw, pitch);
	player->setOnGround(onGround);

	int32_t newChunkX = player->getPos().chunkX;
	int32_t newChunkZ = player->getPos().chunkZ;

	if (oldChunkX != newChunkX || oldChunkZ != newChunkZ) {
		auto* world = player->getWorld();

		world->getChunkManager()
			.updatePlayerLoadArea(player);
	}
}

void PlayHandler::handleRotation(std::shared_ptr<Session> session, PacketReader& reader) {
	Player* player = session->getPlayer();

	float yaw = reader.readFloat();
	float pitch = reader.readFloat();
	const bool onGround = reader.readBoolean();

	if (!std::isfinite(yaw) || !std::isfinite(pitch)) {
		session->onDisconnect();
		return;
	}

	pitch = std::clamp(pitch, -90.0f, 90.0f);
	yaw = std::fmod(yaw, 360.0f);

	player->setRotation(yaw, pitch);
	player->setOnGround(onGround);
}
