#include "Handlers.hpp"
#include "Network/Packet/PacketReader.hpp"
#include "Network/Packet/PacketWriter.hpp"
#include "Network/Protocol/Packets/Status/StatusRequest.hpp"
#include "Network/Protocol/Packets/Status/StatusResponse.hpp"
#include "Network/Protocol/Packets/Status/PingRequest.hpp"
#include "Network/Protocol/Packets/Status/PongResponse.hpp"
#include "Network/Session/Session.hpp"
#include "Service/ServiceContainer.hpp"
#include "Logger/Logger.hpp"

using namespace Status;

void Handler::handleStatus(std::shared_ptr<Session> session, PacketReader& reader, uint32_t packetId) {
	if (packetId == Serverbound::StatusRequestPacket::getProtocolId()) {
		Serverbound::StatusRequestPacket request;
		request.read(reader);

		auto& serverConfig = ServiceContainer::getServerConfig();

		nlohmann::json statusJson;
		statusJson["version"]["name"] = serverConfig.version;
		statusJson["version"]["protocol"] = serverConfig.protocol;

		statusJson["players"]["max"] = serverConfig.maxPlayers;
		statusJson["players"]["online"] = session->getWorldManager().getTotalPlayerCount();
		statusJson["players"]["sample"] = nlohmann::json::array();

		statusJson["description"]["text"] = serverConfig.motd;

		Clientbound::StatusResponsePacket response;
		response.response = statusJson.dump();

		session->sendPacket(response.build());
		
		Logger::logDebug("Sent Status Response JSON", "Handler/Status");
	}
	else if (packetId == Serverbound::PingRequestPacket::getProtocolId()) {
		Serverbound::PingRequestPacket ping;
		ping.read(reader);

		Clientbound::PongResponsePacket pong;
		pong.payload = ping.payload;

		session->sendPacket(pong.build());

		Logger::logDebug("Sent Pong Response (Payload: " + std::to_string(ping.payload) + ")", "Handler/Status");
	}
}