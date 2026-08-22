#include "PlayHandler.hpp"

#include "Network/Packet/PacketReader.hpp"
#include "Network/Session/Session.hpp"
#include "Entity/Player/Player.hpp"
#include "Network/Handlers/PlayHandler/ContainerClick/ContainerClickActions.hpp"

void PlayHandler::handleContainerClick(std::shared_ptr<Session> session, PacketReader& reader) {
	Logger::logInfo("Called Container Click Handler", "handler");

	int32_t containerId = reader.readVarInt();
	int32_t stateId = reader.readVarInt();
	int16_t slot = reader.readShort();
	int8_t button = reader.readUnsignedByte();
	int32_t clickType = reader.readVarInt();

	if (containerId != 0) {
		Logger::logInfo("containerid check failed", "handler");
		return;
	}
	
	Logger::logInfo("ClickType: " + std::to_string(clickType), "handler");

	switch (clickType) {
	case 0: // PICKUP
		ContainerClick::handlePickup(session, slot, button);
		break;

	case 1: // QUICK_MOVE
		ContainerClick::handleQuickMove(session, slot, button);
		break;

	case 2: // SWAP
		ContainerClick::handleSwap(session, slot, button);
		break;

	case 3: // CLONE
		ContainerClick::handleClone(session, slot, button);
		break;

	case 4: // THROW
		ContainerClick::handleThrow(session, slot, button);
		break;

	case 5: // QUICK_CRAFT
		ContainerClick::handleQuickCraft(session, slot, button);
		break;

	case 6: // PICKUP_ALL
		ContainerClick::handlePickupAll(session, slot, button);
		break;

	default:
		break;
	}
}