#include "PlayHandler.hpp"
#include "Network/Packet/PacketReader.hpp"
#include "Network/Session/Session.hpp"
#include "Entity/Player/Player.hpp"
#include "Network/Protocol/Factory/PacketFactory.hpp"

void PlayHandler::handlePlayerAction(std::shared_ptr<Session> session, PacketReader& reader) {
    static const int32_t airId = ServiceContainer::getBlockRegistry().getBlockId("minecraft:air");

	int32_t action = reader.readVarInt();
	BlockPos pos = reader.readPosition();
	uint8_t face = reader.readUnsignedByte();
	int32_t sequence = reader.readVarInt();

    Logger::logInfo(
        "Player action: " + std::to_string(action) +
        " pos=(" + std::to_string(pos.x) + ", " + std::to_string(pos.y) + ", " + std::to_string(pos.z) + ")" +
        " face=" + std::to_string(face) +
        " sequence=" + std::to_string(sequence),
        "Play"
    );

    auto player = session->getPlayer();

    if (!player) {
        return;
    }

    auto world = player->getWorld();

    if (action == 0) {
        if (player->getGameplay().gameMode == 1) {
            world->setBlock(pos.x, pos.y, pos.z, airId);
            return;
        }

        auto& state = player->getBlockBreakState();

        state.breaking = true;
        state.x = pos.x;
        state.y = pos.y;
        state.z = pos.z;
        state.progress = 0.0f;
    }
    else if (action == 2) {
        auto& state = player->getBlockBreakState();

        if (!state.breaking ||
            state.x != pos.x ||
            state.y != pos.y ||
            state.z != pos.z) {
            return;
        }

        state.progress = 1.0f; // temp setting value

        if (state.progress >= 1.0f) {
            world->setBlock(pos.x, pos.y, pos.z, airId);
        }

        state.breaking = false;
        state.progress = 0.0f;
    }
    else if (action == 1) {
        auto& state = player->getBlockBreakState();
        state.breaking = false;
        state.progress = 0.0f;
    }
}