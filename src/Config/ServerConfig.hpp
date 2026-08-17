#pragma once

#include <cstdint>
#include <string>
#include <vector>

struct ServerConfig {
	// --- Server Information ---
	const std::string version = "26.1.2";
	const uint16_t protocol = 775;

	// --- Network Settiongs ---
	std::string serverIp = "0.0.0.0";
	uint16_t serverPort = 25565;
	int32_t compressionThreshold = 256;
	bool onlineMode = false;
	bool enforceSecureChat = false;

	// --- Server Properties ---
	std::string motd = "Daimin";
	int32_t maxPlayers = 20;
	int32_t maxViewDistance = 16;
	int32_t simulationDistance = 12;
	int32_t msPerTick = 50;

	// --- Gameplay & Rules ---
	uint8_t defaultGameMode = 1; // 0: Survival, 1: Creative, 2: Adventure, 3: Spectator
	uint8_t difficulty = 2; // 0: Peaceful, 1: Easy, 2: Normal, 3: Hard
	bool hardcore = false;
	bool pvp = true;
	bool allowFlight = false;
	int32_t spawnProtection = 16;

	// --- UI & Debug ---
	bool reducedDebugInfo = false;
	bool enableRespawnScreen = true;
	bool limitedCrafting = false;

	// --- World Settings ---
	int64_t worldSeed = 0;
	std::string levelType = "default";
	std::vector<std::string> worlds = {
		"minecraft:overworld",
		"minecraft:the_nether",
		"minecraft:the_end"
	};
};
