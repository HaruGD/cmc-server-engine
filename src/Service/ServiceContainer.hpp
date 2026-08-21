#pragma once

#include "Common.h"
#include "Block/BlockRegistry.hpp"
#include "Item/ItemRegistry.hpp"
#include "Network/Handlers/PacketDispatcher/PacketDispatcher.hpp"
#include "Config/ServerConfig.hpp"
#include "Entity/EntityIdGenerator.hpp"
#include "Console/ConsoleManager.hpp"
#include "Console/ServerConsole.hpp"
#include "Network/Session/SessionIdManager.hpp"
#include <array>

class ServiceContainer {
private:
	inline static BlockRegistry m_blockRegistry;
	inline static ItemRegistry m_itemRegistry;
	inline static PacketDispatcher m_packetDispatcher;
	inline static ServerConfig m_serverConfig;
	inline static EntityIdGenerator m_entityIdGenerator;
	inline static ConsoleManager m_consoleManager;
	inline static ServerConsole m_serverConsole;
	inline static SessionIdManager m_sessionIdManager;

public:
	ServiceContainer() = default;
	~ServiceContainer() = default;

	ServiceContainer(const ServiceContainer&) = delete;
	ServiceContainer& operator=(const ServiceContainer&) = delete;

	inline static BlockRegistry& getBlockRegistry() {
		return m_blockRegistry;
	}

	inline static ItemRegistry& getItemRegistry() {
		return m_itemRegistry;
	}

	inline static const PacketDispatcher& getPacketDispatcher() {
		return m_packetDispatcher;
	}

	inline static ServerConfig& getServerConfig() {
		return m_serverConfig;
	}

	inline static EntityIdGenerator& getEntityIdGenerator() {
		return m_entityIdGenerator;
	}

	inline static ConsoleManager& getConsoleManager() {
		return m_consoleManager;
	}

	inline static ServerConsole& getServerConsole() {
		return m_serverConsole;
	}

	inline static SessionIdManager& getSessionIdManager() {
		return m_sessionIdManager;
	}
	
	static std::string uuidToString(const std::array<uint8_t, 16>& uuid) {
		static constexpr char hex[] = "0123456789abcdef";

		std::string result;
		result.reserve(36);

		for (std::size_t i = 0; i < uuid.size(); ++i) {
			if (i == 4 || i == 6 || i == 8 || i == 10) result.push_back('-');

			result.push_back(hex[(uuid[i] >> 4) & 0x0F]);
			result.push_back(hex[uuid[i] & 0x0F]);
		}

		return result;
	}

	static bool isNumber(const std::string& str) {
		if (str.empty()) return false;

		double value;
		auto [ptr, ec] = std::from_chars(str.data(), str.data() + str.size(), value);

		return ec == std::errc{} && ptr == str.data() + str.size();
	}
};