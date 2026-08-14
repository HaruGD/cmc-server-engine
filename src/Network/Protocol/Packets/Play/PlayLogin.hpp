#pragma once

#include "Network/Packet/PacketWriter.hpp"
#include "Network/Protocol/Packets/Play/SpawnInfo.hpp"

struct PlayLogin {
	int32_t entityID = 1;
	bool isHardcore = false;

	std::vector<std::string> worlds = {
		"minecraft:overworld", 
		"minecraft:the_nether", 
		"minecraft:the_end"
	};

	int32_t maxPlayers = 20;
	int32_t viewDistance = 10;
	int32_t simulationDistance = 10;

	bool reducedDebugInfo = false;
	bool enableRespawnScreen = true;
	bool limitedCrafting = false;

	//SpawnInfo spawnInfo;

	bool enforceSecureChat = false;

	void write(PacketWriter& writer) const {
		writer.writeInt(entityID);

		writer.writeBool(isHardcore);

		writer.writeVarInt(static_cast<int32_t>(worlds.size()));

		for (const auto& world : worlds) {
			writer.writeString(world);
		}

		writer.writeVarInt(maxPlayers);
		writer.writeVarInt(viewDistance);
		writer.writeVarInt(simulationDistance);

		writer.writeBool(reducedDebugInfo);
		writer.writeBool(enableRespawnScreen);
		writer.writeBool(limitedCrafting);

		//spawnInfo.write(writer);

		writer.writeBool(enforceSecureChat);
	}
};