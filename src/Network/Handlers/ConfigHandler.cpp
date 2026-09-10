#include "Utils.hpp"
#include "Handlers.hpp"
#include "Logger/Logger.hpp"

#include "Network/Packet/PacketReader.hpp"
#include "Network/Packet/PacketWriter.hpp"

#include "Network/Session/Session.hpp"
#include "Network/Protocol/Factory/PacketFactory.hpp"

#include "Entity/Player/Player.hpp"
#include "Entity/Player/DataSaver/PlayerDataSaveAndLoader.hpp"

#include "World/Chunk/ChunkSerializer/ChunkSerializer.hpp"

#include "Network/Protocol/Packets/Configuration/ClientInformation.hpp"
#include "Network/Protocol/Packets/Configuration/FinishConfiguration.hpp"

#include "Item/ItemInfo.hpp"

#include <iomanip>
#include <sstream>

//using namespace Play;

void Handler::handleConfig(std::shared_ptr<Session> session, PacketReader& reader, uint32_t packetId) {
	if (packetId == Configuration::Serverbound::ClientInformationPacket::getProtocolId()) {
		Configuration::Serverbound::ClientInformationPacket packet;
		packet.read(reader);

		session->playerInfo.viewDistance = packet.viewDistance;
	}
	else if (packetId == Configuration::Serverbound::FinishConfigurationPacket::getProtocolId()) {
		session->setSessionState(SessionState::PLAY);

		Player* player = session->getWorldManager().addPlayer(
			session->getWorldManager().getDefaultWorld()->getName(),
			ServiceContainer::getEntityIdGenerator().getEntityId(),
			Utils::uuidToString(session->playerInfo.uuid),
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

		player->getWorld()->getChunkManager().updatePlayerLoadArea(player);
		player->getWorld()->getChunkViewManager().updatePlayerView(player);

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
	}
}