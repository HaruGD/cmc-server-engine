#include "PacketFactory.hpp"
#include "Entity/Components.hpp"
#include "Service/ServiceContainer.hpp"
#include "Entity/Player/Player.hpp"
#include "World/Chunk/ChunkSerializer/ChunkSerializer.hpp"
#include "Logger/Logger.hpp"
#include <iostream>
#include <array>

namespace PacketFactory {
	std::shared_ptr<Packet> createFeatureFlags() {
		PacketWriter writer;

		writer.writeVarInt(1);
		writer.writeString("minecraft:vanilla");

		return writer.build(ConfigPacket::FEATURE_FLAGS);
	}

	std::vector<std::shared_ptr<Packet>> createRegistryData() {
		std::vector<std::shared_ptr<Packet>> registryData;

		for (const auto& registry : registries) {
			auto packet = RegistryDataBuilder::buildFromFolder(
				ConfigPacket::REGISTRY_DATA,
				registry.registryId,
				registry.folder
			);

			registryData.push_back(packet);
		}

		return registryData;
	}

	std::shared_ptr<Packet> createUpdateTags() {
		auto updateTagsPacket = UpdateTagsBuilder::build(
			ConfigPacket::UPDATE_TAGS,
			updateTags
		);

		return updateTagsPacket;
	}

	std::shared_ptr<Packet> createFinishConfiguration() {
		PacketWriter writer;
		return writer.build(ConfigPacket::FINISH_CONFIGURATION);
	}
}

namespace PlayPacketFactory {
	std::shared_ptr<Packet> createPlayLogin(Player* player) {
		PacketWriter writer;
	
		// Entity ID
		writer.writeInt(player->getEntityId());
	
		// Hardcore
		writer.writeBool(ServiceContainer::getServerConfig().hardcore);
	
		// World names
		writer.writeVarInt(1);
		writer.writeString("minecraft:overworld");
	
		// Server properties
		writer.writeVarInt(ServiceContainer::getServerConfig().maxPlayers); // max players
		writer.writeVarInt(ServiceContainer::getServerConfig().maxViewDistance); // view distance
		writer.writeVarInt(ServiceContainer::getServerConfig().simulationDistance); // simulation distance
	
		writer.writeBool(false); // reduced debug info
		writer.writeBool(true);  // enable respawn screen
		writer.writeBool(false); // limited crafting
	
		// SpawnInfo
		writer.writeVarInt(
			/* minecraft:overworld의 dimension_type numeric ID */
			0
		);
	
		writer.writeString("minecraft:overworld");
	
		writer.writeLong(0); // hashed seed
	
		writer.writeUnsignedByte(player->getGameplay().gameMode); // game mode: creative
		writer.writeByte(player->getGameplay().previousGameMode);        // previous game mode
	
		writer.writeBool(false); // debug world
		writer.writeBool(false); // flat world
	
		// Optional death location: 없음
		writer.writeBool(false);
	
		writer.writeVarInt(player->getGameplay().portalCooldownTicks);  // portal cooldown
		writer.writeVarInt(63); // sea level
	
		// Secure chat 강제 여부
		writer.writeBool(ServiceContainer::getServerConfig().enforceSecureChat);
	
		return writer.build(PlayPacket::LOGIN);
	}

	std::shared_ptr<Packet> createStartWaitingforLevelChunks() {
		PacketWriter writer;
	
		writer.writeUnsignedByte(13);
		writer.writeFloat(0.0f);
	
		return writer.build(PlayPacket::GAME_EVENT);
	}

	std::shared_ptr<Packet> createSetChunkCacheCenter(int32_t chunkX, int32_t chunkZ) {
		PacketWriter writer;
	
		writer.writeVarInt(chunkX);
		writer.writeVarInt(chunkZ);
	
		return writer.build(PlayPacket::SET_CHUNK_CACHE_CENTER);
	}

	std::shared_ptr<Packet> createSynchronizePlayerPosition(double x, double y, double z, double mx, double my, double mz, float yaw, float pitch) {
		PacketWriter writer;
	
		writer.writeVarInt(1); // teleport ID
	
		writer.writeDouble(x);  // X
		writer.writeDouble(y); // Y
		writer.writeDouble(z);  // Z
	
		writer.writeDouble(mx); // velocity X
		writer.writeDouble(my); // velocity Y
		writer.writeDouble(mz); // velocity Z
	
		writer.writeFloat(yaw); // yaw
		writer.writeFloat(pitch); // pitch
	
		writer.writeInt(0); // 전부 절대값
	
		return writer.build(PlayPacket::SYNCHRONIZE_PLAYER_POSITION);
	}

	std::shared_ptr<Packet> createChunkBatchStart() {
		PacketWriter writer;
		return writer.build(PlayPacket::CHUNK_BATCH_START);
	}

	std::shared_ptr<Packet>
		createChunkDataAndUpdateLight(const SerializedChunk& chunk) {
		PacketWriter writer;
		PacketWriter chunkData;

		// =========================
		// Chunk position
		// =========================

		writer.writeInt(chunk.x);
		writer.writeInt(chunk.z);


		// =========================
		// Heightmaps
		// =========================

		// 아직 heightmap 구현 안 함
		writer.writeVarInt(0);


		// =========================
		// Chunk section data
		// =========================

		for (const auto& section : chunk.sections) {
			// -------------------------
			// Counts
			// -------------------------

			chunkData.writeShort(section.nonAirBlockCount);

			// fluidCount
			chunkData.writeShort(0);


			// -------------------------
			// Block states
			// -------------------------

			const auto& blocks = section.blockStates;

			chunkData.writeByte(blocks.bitsPerEntry);

			if (blocks.bitsPerEntry == 0) {
				// Single value palette
				chunkData.writeVarInt(blocks.palette[0]);
			}
			else {
				// Local palette
				chunkData.writeVarInt(
					static_cast<int32_t>(blocks.palette.size())
				);

				for (uint32_t id : blocks.palette) {
					chunkData.writeVarInt(id);
				}

				// 26.1.2:
				// long array 앞에 길이 VarInt 없음
				for (uint64_t value : blocks.data) {
					chunkData.writeLong(
						static_cast<int64_t>(value)
					);
				}
			}


			// -------------------------
			// Biomes
			// -------------------------

			const auto& biomes = section.biomes;

			chunkData.writeByte(biomes.bitsPerEntry);

			if (biomes.bitsPerEntry == 0) {
				// Single biome
				chunkData.writeVarInt(biomes.palette[0]);
			}
			else {
				chunkData.writeVarInt(
					static_cast<int32_t>(biomes.palette.size())
				);

				for (uint32_t id : biomes.palette) {
					chunkData.writeVarInt(id);
				}

				for (uint64_t value : biomes.data) {
					chunkData.writeLong(
						static_cast<int64_t>(value)
					);
				}
			}
		}


		// =========================
		// Chunk section blob
		// =========================

		writer.writeVarInt(
			static_cast<int32_t>(chunkData.size())
		);

		writer.writeBytes(
			chunkData.getBuffer()
		);


		// =========================
		// Block entities
		// =========================

		writer.writeVarInt(0);


		// =========================
		// Light data
		// =========================

		//
		// Overworld:
		//
		// 24 chunk sections:
		// -64 .. 319
		//
		// Light engine에는 위/아래 한 섹션씩 추가됨:
		//
		// 24 + 2 = 26 light sections
		//

		constexpr int LIGHT_SECTION_COUNT = 26;

		constexpr uint64_t LIGHT_MASK =
			(1ULL << LIGHT_SECTION_COUNT) - 1ULL;


		// -------------------------
		// Sky light mask
		// -------------------------
		//
		// 실제 sky light array를 보내지 않음.
		//

		writer.writeVarInt(0);


		// -------------------------
		// Block light mask
		// -------------------------
		//
		// 실제 block light array를 보내지 않음.
		//

		writer.writeVarInt(0);


		// -------------------------
		// Empty sky light mask
		// -------------------------
		//
		// 모든 light section을 empty로 표시.
		//

		writer.writeVarInt(1);

		writer.writeLong(
			static_cast<int64_t>(LIGHT_MASK)
		);


		// -------------------------
		// Empty block light mask
		// -------------------------

		writer.writeVarInt(1);

		writer.writeLong(
			static_cast<int64_t>(LIGHT_MASK)
		);


		// -------------------------
		// Sky light updates
		// -------------------------

		writer.writeVarInt(0);


		// -------------------------
		// Block light updates
		// -------------------------

		writer.writeVarInt(0);


		// =========================
		// Build packet
		// =========================

		return writer.build(
			PlayPacket::CHUNK_DATA_AND_UPDATE_LIGHT
		);
	}

	std::shared_ptr<Packet> createChunkBatchFinished(unsigned int count) {
		PacketWriter writer;
	
		writer.writeVarInt(count);
	
		return writer.build(PlayPacket::CHUNK_BATCH_FINISHED);
	}

	std::shared_ptr<Packet> createForgetLevelChunk(int32_t chunkX, int32_t chunkZ) {
		PacketWriter writer;

		writer.writeInt(chunkZ);
		writer.writeInt(chunkX);

		return writer.build(PlayPacket::FORGET_LEVEL_CHUNK);
	}
}

constexpr uint8_t ABILITY_INVULNERABLE = 0x01;
constexpr uint8_t ABILITY_FLYING = 0x02;
constexpr uint8_t ABILITY_ALLOW_FLYING = 0x04;
constexpr uint8_t ABILITY_INSTABUILD = 0x08;

namespace PlayerAbilitiesPacket {
	std::shared_ptr<Packet> createPlayerAbilities(const PlayerAbilitiesComponent& playerAbilities) {
		uint8_t flags = 0;

		if (playerAbilities.invulnerable)
			flags |= ABILITY_INVULNERABLE;

		if (playerAbilities.flying)
			flags |= ABILITY_FLYING;

		if (playerAbilities.allowFlying)
			flags |= ABILITY_ALLOW_FLYING;

		if (playerAbilities.instabuild)
			flags |= ABILITY_INSTABUILD;

		PacketWriter writer;

		writer.writeByte(flags);

		writer.writeFloat(playerAbilities.flyingSpeed);
		writer.writeFloat(playerAbilities.walkingSpeed);
		
		return writer.build(ClientboundPlayPacket::PLAYER_ABILITIES);
	}
}

namespace PlayerInventory {
	void writeItemStack(PacketWriter& writer, const ItemStack& stack) {
		if (stack.isEmpty()) {
			writer.writeVarInt(0);
			return;
		}

		writer.writeVarInt(stack.count);
		writer.writeVarInt(stack.itemId);

		writer.writeVarInt(0); // positiveCount
		writer.writeVarInt(0); // negativeCount
	}

	std::shared_ptr<Packet> createContainerSetContent(int32_t stateId, const std::array<ItemStack, 46>& items, const ItemStack& carriedItem) {
		PacketWriter writer;

		writer.writeVarInt(0);
		writer.writeVarInt(stateId);

		writer.writeVarInt(static_cast<int32_t>(items.size()));

		for (const auto& item : items) {
			writeItemStack(writer, item);
		}

		writeItemStack(writer, carriedItem);

		return writer.build(PlayPacket::CONTAINER_SET_CONTENT);
	}

	std::shared_ptr<Packet> createSetPlayerInventory(int32_t slot, const ItemStack& item) {
		PacketWriter writer;

		writer.writeVarInt(slot);
		writeItemStack(writer, item);

		return writer.build(PlayPacket::SET_PLAYER_INVENTORY);
	}
}