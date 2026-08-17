#include "Handlers.hpp"
#include "Network/Protocol/Packets/Login/LoginPackets.hpp"
#include "Network/Packet/PacketReader.hpp"
#include "Network/Packet/PacketWriter.hpp"
#include "Network/Session/Session.hpp"
#include "Network/Protocol/Factory/PacketFactory.hpp"
#include "Logger/Logger.hpp"

void Handler::handleLogin(std::shared_ptr<Session> session, PacketReader& reader, uint32_t packetId) {
	if (packetId == 0x00) {
		LoginStartPacket loginStart;
		loginStart.read(reader);

		Logger::logInfo("Player joining: " + loginStart.username, "Login");

		session->setPlayerName(loginStart.username);

		session->playerInfo.name = loginStart.username;
		session->playerInfo.uuid = loginStart.playerUuid;

		LoginSuccessPacket loginSuccess;
		loginSuccess.username = loginStart.username;
		loginSuccess.uuid = loginStart.playerUuid;

		PacketWriter writer;
		loginSuccess.write(writer);

		session->sendPacket(writer.build(0x02));

		//Logger::logInfo("Sent Login Success (0x02). Waiting for Login Acknowledged (0x03)...", "Handler/Login");
	}
	else if (packetId == 0x03) {
		//Logger::logInfo("Received Login Acknowledged from client!", "Handler/Login");

		session->setSessionState(SessionState::CONFIGURATION);
		//Logger::logInfo("Transitioned to CONFIGURATION state", "Session");

		auto featureFlagsPacket = PacketFactory::createFeatureFlags();
		session->sendPacket(featureFlagsPacket);

		for (const auto& registryPacket : PacketFactory::createRegistryData()) {
			session->sendPacket(registryPacket);
		}

		auto updateTagsPacket = PacketFactory::createUpdateTags();
		session->sendPacket(updateTagsPacket);

		auto finishConfigurationPacket = PacketFactory::createFinishConfiguration();
		session->sendPacket(finishConfigurationPacket);
	}
}