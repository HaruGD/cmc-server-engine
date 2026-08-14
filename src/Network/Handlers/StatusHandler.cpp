#include "Handlers.hpp"
#include "Network/Packet/PacketReader.hpp"
#include "Network/Packet/PacketWriter.hpp"
#include "Network/Protocol/Packets/Status/StatusPackets.hpp"
#include "Network/Session/Session.hpp"
#include "Service/ServiceContainer.hpp"
#include "Logger/Logger.hpp"

using json = nlohmann::json;

void Handler::handleStatus(std::shared_ptr<Session> session, PacketReader& reader, uint32_t packetId) {
	if (packetId == 0x00) {
		StatusRequestPacket request;
		request.read(reader);

		auto& serverConfig = ServiceContainer::getServerConfig();

		json statusJson;
		statusJson["version"]["name"] = serverConfig.version;
		statusJson["version"]["protocol"] = serverConfig.protocol;

		statusJson["players"]["max"] = serverConfig.maxPlayers;
		statusJson["players"]["online"] = session->getWorldManager().getTotalPlayerCount();
		statusJson["players"]["sample"] = json::array();

		statusJson["description"]["text"] = serverConfig.motd;

		PacketWriter writer;
		StatusResponsePacket response;
		response.jsonResponse = statusJson.dump();
		response.write(writer);

		session->sendPacket(writer.build(0x00));
		
		Logger::logDebug("Sent Status Response JSON", "Handler/Status");
	}
	else if (packetId == 0x01) {
		PingPongPacket64 ping;
		ping.read(reader);

		PacketWriter writer;
		ping.write(writer);

		session->sendPacket(writer.build(0x01));

		Logger::logDebug("Sent Pong Response (Payload: " + std::to_string(ping.payload) + ")", "Handler/Status");
	}
}