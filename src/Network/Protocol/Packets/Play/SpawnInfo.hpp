//#pragma once
//
//#include "Network/Packet/PacketWriter.hpp"
//
//struct SpawnInfo {
//	int32_t dimensionTypeId = 0;
//	std::string worldName = "minecraft:overworld";
//	int64_t hashedSeed = 0;
//
//	uint8_t gameMode = 1;
//	int8_t previousGameMode = -1;
//
//	bool isDebugWorld = false;
//	bool isFlatWorld = false;
//
//	bool hasDeathLocation = false;
//	int32_t lastDeathX = 0;
//	int32_t lastDeathY = 0;
//	int32_t lastDeathZ = 0;
//
//	int32_t portalCooldown = 0;
//	int32_t seaLevel = 63;
//
//	void write(PacketWriter& writer) const {
//		writer.writeVarInt(dimensionTypeId);
//		writer.writeString(worldName);
//
//		writer.writeLong(hashedSeed);
//
//		writer.writeUnsignedByte(gameMode);
//		writer.writeByte(previousGameMode);
//
//		writer.writeBool(isDebugWorld);
//		writer.writeBool(isFlatWorld);
//
//		writer.writeBool(hasDeathLocation);
//
//		if (hasDeathLocation) {
//			writer.writeString(lastDeathWorld);
//
//			writer.writePosition(
//				lastDeathX,
//				lastDeathY,
//				lastDeathZ
//			);
//		}
//
//		writer.writeVarInt(portalCooldown);
//		writer.writeVarInt(seaLevel);
//	}
//};