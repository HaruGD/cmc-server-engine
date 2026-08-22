#include "Handlers.hpp"
#include "Network/Protocol/Packets/Login/LoginPackets.hpp"
#include "Network/Packet/PacketReader.hpp"
#include "Network/Packet/PacketWriter.hpp"
#include "Network/Session/Session.hpp"
#include "Network/Protocol/Factory/PacketFactory.hpp"
#include "Logger/Logger.hpp"
#include "Network/Handlers/PlayHandler/PlayHandler.hpp"

void Handler::handlePlay(std::shared_ptr<Session> session, PacketReader& reader, uint32_t packetId) {
	//Logger::logInfo(
	//	"PLAY packet id = " + std::to_string(packetId),
	//	"Play"
	//);

	if (packetId == 0x2C) {
		Logger::logInfo("Player Loaded", "Play");
	}

	if (packetId == ServerboundPlayPacket::KEEP_ALIVE) {
		int64_t responseId = reader.readLong();

		if (responseId == session->getLastKeepAliveId()) {
			//std::cout << "[KeepAlive] Valid response: " << responseId << std::endl;

			session->onKeepAliveResponse();
		}
	}
	else {
		if (packetId != ServerboundPlayPacket::PLAYER_POSITION &&
			packetId != ServerboundPlayPacket::PLAYER_POSITION_ROTATION &&
			packetId != ServerboundPlayPacket::PLAYER_ROTATION &&
			packetId != 0x0D)
		{
			//Logger::logInfo("Called Handle Play: " + std::to_string(packetId), "Play");
		}

		switch (packetId) {
		case ServerboundPlayPacket::PLAYER_POSITION:
			PlayHandler::handlePosition(session, reader);
			break;

		case ServerboundPlayPacket::PLAYER_POSITION_ROTATION:
			PlayHandler::handlePositionRotation(session, reader);
			break;

		case ServerboundPlayPacket::PLAYER_ROTATION:
			PlayHandler::handleRotation(session, reader);
			break;

		case ServerboundPlayPacket::PLAYER_ABILITIES:
			PlayHandler::handlePlayerAbilities(session, reader);
			break;

		case ServerboundPlayPacket::PLAYER_ACTION:
			PlayHandler::handlePlayerAction(session, reader);
			break;

		case PlayPacket::CONTAINER_CLICK:
			PlayHandler::handleContainerClick(session, reader);
			break;
		}
	}
}