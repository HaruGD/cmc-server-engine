#include "ServerConfigLoader.hpp"
#include "FileSystem/FileJson.hpp"
#include "Logger/Logger.hpp"

void ServerConfigLoader::loadConfig(ServerConfig& serverConfig) {
	json config = JsonLoader::loadJson("server.properties");

	if (config.is_null()) {
		Logger::logWarn("Failed to load server.properties", "Server");
		return;
	}

	if (config.contains("easter-egg")) {
		if (config["easter-egg"] == true) {
			return;
		}
	}

	serverConfig.serverIp = config["ip"];
	serverConfig.serverPort = config["port"];
	serverConfig.compressionThreshold = config["compression-threshold"];
	serverConfig.onlineMode = config["online-mode"];
	serverConfig.enforceSecureChat = config["enforce-secure-chat"];
	serverConfig.motd = config["motd"];
	serverConfig.maxPlayers = config["max-players"];
	serverConfig.maxViewDistance = config["max-view-distance"];
	serverConfig.simulationDistance = config["simulation-distance"];
	serverConfig.defaultGameMode = config["default-gamemode"];

	if (config["difficulty"] == "peaceful") {
		serverConfig.difficulty = 0;
	}
	else if (config["difficulty"] == "easy") {
		serverConfig.difficulty = 1;
	}
	else if (config["difficulty"] == "normal") {
		serverConfig.difficulty = 2;
	}
	else if (config["difficulty"] == "hard") {
		serverConfig.difficulty = 3;
	}

	serverConfig.hardcore = config["hardcore"];
	serverConfig.pvp = config["pvp"];
	serverConfig.allowFlight = config["allow-flight"];
	serverConfig.spawnProtection = config["spawn-protection"];
	serverConfig.worldSeed = config["world-seed"];
}