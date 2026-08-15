#include "PacketDispatcher.hpp"
#include "Network/Session/Session.hpp"
#include <iostream>

void PacketDispatcher::dispatch(std::shared_ptr<Session> session, const std::vector<uint8_t>& rawData) const {
	PacketReader reader(rawData);

	uint32_t packetId = reader.readVarInt();

	try {
		switch (session->getSessionState()) {
		case SessionState::HANDSHAKE:
			Handler::handleHandshake(session, reader, packetId);
			break;

		case SessionState::STATUS:
			Handler::handleStatus(session, reader, packetId);
			break;

		case SessionState::LOGIN:
			Handler::handleLogin(session, reader, packetId);
			break;

		case SessionState::CONFIGURATION:
			Handler::handleConfig(session, reader, packetId);
			break;

		case SessionState::PLAY:
			Handler::handlePlay(session, reader, packetId);
			break;
		}
	}
	catch (const std::exception& e) {
		std::cerr << "[Session] Packet parsing error: " << e.what() << std::endl;
		session->onDisconnect();
	}
}
