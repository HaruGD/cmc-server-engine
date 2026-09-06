#include "Handlers.hpp"

#include "Network/Protocol/Packets/Login/Hello.hpp"
#include "Network/Protocol/Packets/Login/LoginFinished.hpp"
#include "Network/Protocol/Packets/Login/LoginAcknowledged.hpp"

#include "Network/Protocol/Packets/Configuration/UpdateEnabledFeatures.hpp"
#include "Network/Protocol/Packets/Configuration/RegistryData.hpp"
#include "Network/Protocol/Packets/Configuration/UpdateTags.hpp"
#include "Network/Protocol/Packets/Configuration/FinishConfiguration.hpp"

#include "Network/Packet/PacketReader.hpp"
#include "Network/Packet/PacketWriter.hpp"

#include "Network/Session/Session.hpp"
#include "Network/Protocol/Factory/PacketFactory.hpp"
#include "Logger/Logger.hpp"

using namespace Login;

void Handler::handleLogin(std::shared_ptr<Session> session, PacketReader& reader, uint32_t packetId) {
	if (packetId == Serverbound::HelloPacket::getProtocolId()) {
		Serverbound::HelloPacket request;
		request.read(reader);

		Logger::logInfo("Player joining: " + request.username, "Login");

		session->setPlayerName(request.username);

		session->playerInfo.name = request.username;
		session->playerInfo.uuid = request.uuid;

		Clientbound::LoginFinishedPacket response;
		response.username = request.username;
		response.uuid = request.uuid;

		session->sendPacket(response.build());
	}
	else if (packetId == Serverbound::LoginAcknowledgedPacket::getProtocolId()) {
		session->setSessionState(SessionState::CONFIGURATION);

		{
			Configuration::Clientbound::UpdateEnabledFeaturesPacket packet;
			packet.features.push_back("minecraft:vanilla");

			session->sendPacket(packet.build());
		}

		{
			for (const auto& registry : registries) {
				Configuration::Clientbound::RegistryDataPacket packet;
				packet.registry = registry;

				session->sendPacket(packet.build());
			}
		}

		{
			Configuration::Clientbound::UpdateTagsPacket packet;
			session->sendPacket(packet.build());
		}

		{
			Configuration::Clientbound::FinishConfigurationPacket packet;
			session->sendPacket(packet.build());
		}
	}
}