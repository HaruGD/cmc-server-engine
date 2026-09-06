#include "Handlers.hpp"
#include "Network/Protocol/Packets/Handshake/Handshake.hpp"
#include "Network/Session/Session.hpp"
#include "Logger/Logger.hpp"

using namespace Handshake;

void Handler::handleHandshake(std::shared_ptr<Session> session, PacketReader& reader, uint32_t packetId) {
	Serverbound::HandshakePacket packet;
	packet.read(reader);

	Logger::logDebug("Protocol: " + std::to_string(packet.protocolVersion)
		+ ", Address: " + packet.serverAddress + ":" + std::to_string(packet.serverPort)
		+ ", NextState: " + std::to_string(packet.nextState), "Handler/Handshake");

	if (packet.nextState == 1) {
		session->setSessionState(SessionState::STATUS);
	}
	else if (packet.nextState == 2) {
		session->setSessionState(SessionState::LOGIN);
	}
	else {
		session->onDisconnect();
	}
}