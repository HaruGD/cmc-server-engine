#pragma once

#include "Common.h"

#include "Network/Packet/PacketWriter.hpp"
#include "Network/Protocol/Packets/Play/PlayLogin.hpp"
#include "Network/Protocol/PacketIds.hpp"
#include "Network/Protocol/Registries.hpp"
#include "Network/Protocol/UpdateTags.hpp"
#include "RegistryDataBuilder.hpp"
#include "Entity/Components.hpp"
#include "World/Chunk/Chunk.hpp"

class Player;
struct SerializedChunk;

using Packet = std::vector<uint8_t>;

namespace PacketFactory {
	std::shared_ptr<Packet> createFeatureFlags();
	std::vector<std::shared_ptr<Packet>> createRegistryData();
	std::shared_ptr<Packet> createUpdateTags();
	std::shared_ptr<Packet> createFinishConfiguration();
}

namespace PlayPacketFactory {
	std::shared_ptr<Packet> createPlayLogin(Player* player);
	std::shared_ptr<Packet> createStartWaitingforLevelChunks();
	std::shared_ptr<Packet> createSetChunkCacheCenter(int32_t chunkX, int32_t chunkZ);
	std::shared_ptr<Packet> createSynchronizePlayerPosition(double x, double y, double z, double mx, double my, double mz, float yaw, float pitch);
	std::shared_ptr<Packet> createChunkBatchStart();
	std::shared_ptr<Packet> createChunkDataAndUpdateLight(const SerializedChunk& chunk);
	std::shared_ptr<Packet> createChunkBatchFinished(unsigned int count);
	std::shared_ptr<Packet> createForgetLevelChunk(int32_t chunkX, int32_t chunkZ);
}

namespace PlayerAbilitiesPacket{
	std::shared_ptr<Packet> createPlayerAbilities(const PlayerAbilitiesComponent& playerAbilities);
}