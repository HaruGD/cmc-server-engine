#include "Handlers.hpp"
#include "Network/Packet/PacketReader.hpp"
#include "Network/Session/Session.hpp"
#include "Logger/Logger.hpp"

void Handler::handleHandshake(std::shared_ptr<Session> session, PacketReader& reader, uint32_t packetId) {
	int32_t protocolVersion = reader.readVarInt();
	std::string serverAddress = reader.readString();
	uint16_t serverPort = reader.readUnsignedShort();
	int32_t nextState = reader.readVarInt();

	Logger::logDebug("Protocol: " + std::to_string(protocolVersion)
		+ ", Address: " + serverAddress + ":" + std::to_string(serverPort)
		+ ", NextState: " + std::to_string(nextState), "Handler/Handshake");

	if (nextState == 1) {
		session->setSessionState(SessionState::STATUS);
	}
	else if (nextState == 2) {
		session->setSessionState(SessionState::LOGIN);
	}
	else {
		session->onDisconnect();
	}
}