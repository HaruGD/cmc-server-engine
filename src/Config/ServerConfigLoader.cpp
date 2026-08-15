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
	if (config.contains("ip")) serverConfig.serverIp = config["ip"];
	if (config.contains("port")) serverConfig.serverPort = config["port"];
	if (config.contains("compression-threshold")) serverConfig.compressionThreshold = config["compression-threshold"];
	if (config.contains("online-mode")) serverConfig.onlineMode = config["online-mode"];
	if (config.contains("enforce-secure-chat")) serverConfig.enforceSecureChat = config["enforce-secure-chat"];
	if (config.contains("motd")) serverConfig.motd = config["motd"];
	if (config.contains("max-players")) serverConfig.maxPlayers = config["max-players"];
	if (config.contains("max-view-distance")) serverConfig.maxViewDistance = config["max-view-distance"];
	if (config.contains("simulation-distance")) serverConfig.simulationDistance = config["simulation-distance"];
	if (config.contains("default-gamemode")) serverConfig.defaultGameMode = config["default-gamemode"];

	if (config.contains("difficulty")) {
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
	}

	if (config.contains("hardcore")) serverConfig.hardcore = config["hardcore"];
	if (config.contains("pvp")) serverConfig.allowFlight = config["pvp"];
	if (config.contains("allow-flight")) serverConfig.allowFlight = config["allow-flight"];
	if (config.contains("spawn-protection")) serverConfig.spawnProtection = config["spawn-protection"];
	if (config.contains("world-seed")) serverConfig.worldSeed = config["world-seed"];
}