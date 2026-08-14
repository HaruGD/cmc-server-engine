#include "PlayHandler.hpp"
#include "Network/Packet/PacketReader.hpp"
#include "Network/Session/Session.hpp"
#include "Entity/Player/Player.hpp"
#include "Network/Protocol/Factory/PacketFactory.hpp"

constexpr uint8_t SERVERBOUND_ABILITY_FLYING = 0x02;

void PlayHandler::handlePlayerAbilities(std::shared_ptr<Session> session, PacketReader& reader) {
	Player* player = session->getPlayer();
	if (player == nullptr) return;

	if (!reader.hasRemaining()) {
		Logger::logWarn("Invalid Player Abilities packet: missing flags", "Handler/Play");
		return;
	}

	const uint8_t flags = reader.readUnsignedByte();
	const bool requestedFlying = (flags & SERVERBOUND_ABILITY_FLYING) != 0;

	auto& abilities = player->getAbilitiesComponent();

	if (abilities.allowFlying) {
		abilities.flying = requestedFlying;

		Logger::logInfo("Player flying state changed: " + std::to_string(abilities.flying), "Handler/Play");
	}
	else {
		abilities.flying = false;

		if (requestedFlying) {
			session->sendPacket(PlayerAbilitiesPacket::createPlayerAbilities(abilities));
		}
	}
}