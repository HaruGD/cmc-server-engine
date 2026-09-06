#pragma once

#include "Common.h"

#include "Network/Packet/PacketWriter.hpp"
#include "Network/Protocol/Packets/Play/PlayLogin.hpp"
#include "Network/Protocol/PacketRegistry/PacketIds.hpp"
#include "Network/Protocol/Registries.hpp"
#include "Network/Protocol/UpdateTags.hpp"
#include "RegistryDataBuilder.hpp"
#include "Entity/Components.hpp"
#include "World/Chunk/Chunk.hpp"
#include "Item/ItemInfo.hpp"
#include <array>

class Player;
struct SerializedChunk;

using PacketBuffer = std::vector<uint8_t>;

namespace PacketFactory {
	std::vector<std::shared_ptr<PacketBuffer>> createRegistryData();
	std::shared_ptr<PacketBuffer> createUpdateTags();
}

namespace PlayPacketFactory {
	std::shared_ptr<PacketBuffer> createPlayLogin(Player* player);
	std::shared_ptr<PacketBuffer> createStartWaitingforLevelChunks();
	std::shared_ptr<PacketBuffer> createSetChunkCacheCenter(int32_t chunkX, int32_t chunkZ);
	std::shared_ptr<PacketBuffer> createSynchronizePlayerPosition(double x, double y, double z, double mx, double my, double mz, float yaw, float pitch);
	std::shared_ptr<PacketBuffer> createChunkBatchStart();
	std::shared_ptr<PacketBuffer> createChunkDataAndUpdateLight(const SerializedChunk& chunk);
	std::shared_ptr<PacketBuffer> createChunkBatchFinished(unsigned int count);
	std::shared_ptr<PacketBuffer> createForgetLevelChunk(int32_t chunkX, int32_t chunkZ);
}

namespace PlayerAbilitiesPacket{
	std::shared_ptr<PacketBuffer> createPlayerAbilities(const PlayerAbilitiesComponent& playerAbilities);
}

namespace PlayerInventory {
	void writeItemStack(PacketWriter& writer, const ItemStack& stack);

	std::shared_ptr<PacketBuffer> createContainerSetContent(int32_t stateId, const std::array<ItemStack, 46>& items, const ItemStack& carriedItem);

	std::shared_ptr<PacketBuffer> createSetPlayerInventory(int32_t slot, const ItemStack& item);
}