#pragma once

#include "ServerConfig.hpp"

class ServerConfigLoader {
public:
	static void loadConfig(ServerConfig& serverConfig);
};