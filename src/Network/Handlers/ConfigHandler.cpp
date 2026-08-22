#include "Handlers.hpp"
#include "Network/Protocol/Packets/Login/LoginPackets.hpp"
#include "Network/Packet/PacketReader.hpp"
#include "Network/Packet/PacketWriter.hpp"
#include "Network/Session/Session.hpp"
#include "Network/Protocol/Factory/PacketFactory.hpp"
#include "Logger/Logger.hpp"
#include "Entity/Player/Player.hpp"
#include "World/Chunk/ChunkSerializer/ChunkSerializer.hpp"
#include "Entity/Player/DataSaver/PlayerDataSaveAndLoader.hpp"
#include "Item/ItemInfo.hpp"
#include "TempEventer/TempEventer.hpp"
#include <iomanip>
#include <sstream>

void Handler::handleConfig(std::shared_ptr<Session> session, PacketReader& reader, uint32_t packetId) {
	if (packetId == 0x00) {
		// Client Information (serverbound)
		std::string locale = reader.readString();
		int8_t viewDistance =
			static_cast<int8_t>(reader.readUnsignedByte());

		int32_t chatMode = reader.readVarInt();
		bool chatColors = reader.readBoolean();
		uint8_t skinParts = reader.readUnsignedByte();
		int32_t mainHand = reader.readVarInt();
		bool enableTextFiltering = reader.readBoolean();
		bool allowServerListings = reader.readBoolean();
		int32_t particleStatus = reader.readVarInt();

		session->playerInfo.viewDistance = viewDistance;

		//Logger::logInfo("Client Info, Locale: " + locale + ", View Distance: " + std::to_string(static_cast<int>(viewDistance)), "Handler/Config");
	}
	else if (packetId == 0x03) {
		//Logger::logInfo("Received Acknowledge Finish Config from client!", "Handler/Config");

		session->setSessionState(SessionState::PLAY);
		//Logger::logInfo("Transitioned to PLAY state!", "Session");

		Player* player = session->getWorldManager().addPlayer(
			session->getWorldManager().getDefaultWorld()->getName(),
			ServiceContainer::getEntityIdGenerator().getEntityId(),
			ServiceContainer::uuidToString(session->playerInfo.uuid),
			session->playerInfo.name,
			session
		);

		if (player == nullptr) {
			Logger::logError("Failed to add player to world", "Handler/Config");
			session->onDisconnect();
			return;
		}

		player->setViewDistance(session->playerInfo.viewDistance);

		session->setPlayer(player);

		if (PlayerDataSaveAndLoader::hasPlayerData(player->getUuid())) {
			const auto playerData = PlayerDataSaveAndLoader::loadPlayerData(player->getUuid());
			player->loadPlayerData(*playerData);
		}

		const int chunkX = player->getPos().chunkX;
		const int chunkZ = player->getPos().chunkZ;

		session->sendPacket(PlayPacketFactory::createPlayLogin(player));

		session->sendPacket(PlayerAbilitiesPacket::createPlayerAbilities(player->getAbilitiesComponent()));

		session->sendPacket(PlayPacketFactory::createStartWaitingforLevelChunks());
		session->sendPacket(PlayPacketFactory::createSetChunkCacheCenter(chunkX, chunkZ));
		session->sendPacket(PlayPacketFactory::createSynchronizePlayerPosition
		(player->getPos().x, player->getPos().y, player->getPos().z,
			player->getPos().motionX, player->getPos().motionY, player->getPos().motionZ,
			player->getPos().yaw, player->getPos().pitch)
		);
		//->sendPacket(PlayPacketFactory::createChunkBatchStart());

		//Chunk& chunk = player->getWorld()->getChunkManager().loadChunk(chunkX, chunkZ);

		//session->sendPacket(
		//	PlayPacketFactory::createChunkDataAndUpdateLight(ChunkSerializer::serialize(chunk))
		//);

		//int count = 1;
		//for (int z = chunkZ - 8; z <= chunkZ + 8; ++z) {
		//	for (int x = chunkX - 8; x <= chunkX + 8; ++x) {
		//		if (x == chunkX && z == chunkZ) continue;
		//		session->sendPacket(PlayPacketFactory::createChunkDataAndUpdateLight(ChunkSerializer::serialize(player->getWorld()->getChunkManager().loadChunk(x, z))));
		//		count++;
		//	}
		//}

		//session->sendPacket(PlayPacketFactory::createChunkBatchFinished(count));

		player->getWorld()->getChunkManager().updatePlayerLoadArea(player);
		player->getWorld()->getChunkViewManager().updatePlayerView(player);

		//Eventer eventer;

		//eventer.run(player);

		session->sendPacket(
			PlayerInventory::createContainerSetContent(
				0,
				player->buildInventoryMenuSlots(),
				ItemStack{}
			)
		);

		session->startKeepAliveTimer();

		std::ostringstream oss;
		oss << std::fixed << std::setprecision(2);

		std::string posLog = "";

		oss << player->getPos().x;
		posLog += oss.str() + ", ";

		oss.str("");
		oss.clear();

		oss << player->getPos().y;
		posLog += oss.str() + ", ";

		oss.str("");
		oss.clear();

		oss << player->getPos().z;
		posLog += oss.str();

		std::string log = player->getName()
			+ "[" + session->getIpAddress() + ":" + std::to_string(session->getSourcePort())
			+ "] logged in with entity id " + std::to_string(player->getEntityId())
			+ " at (" + posLog + ")";
		Logger::logInfo(log, "Network");



		//ItemStack stack;

		//stack.itemId = 100;
		//stack.count = 1;
		//stack.components.set("minecraft:damage", int32_t(15));

		//nlohmann::json json;
		//json["itemId"] = stack.itemId;
		//json["count"] = stack.count;
		//json["components"] = stack.components.toJson();

		//std::cout << json.dump(4) << std::endl;

		//ItemStack loaded;


		//loaded.itemId = json["itemId"].get<int32_t>();
		//loaded.count = json["count"].get<int32_t>();
		//loaded.components.fromJson(json["components"]);


		//std::cout << "itemId: " << loaded.itemId << std::endl;
		//std::cout << "count: " << loaded.count << std::endl;
		//std::cout << "damage: " << loaded.components.getOr<int32_t>("minecraft:damage", 0) << std::endl;
	}
}