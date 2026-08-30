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
#include "Entity/UUID/UUIDManager.hpp"
#include "Entity/EntityTypeRegistry/EntityTypeRegistry.hpp"
#include "Network/Protocol/PacketRegistry/PacketRegistry.hpp"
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
	inline static UUIDManager m_uuidManager;
	inline static EntityTypeRegistry m_entityTypeRegistry;
	inline static PacketRegistry m_packetRegistry;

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

	inline static UUIDManager& getUUIDManager() {
		return m_uuidManager;
	}

	inline static EntityTypeRegistry& getEntityTypeRegistry() {
		return m_entityTypeRegistry;
	}

	inline static PacketRegistry& getPacketRegistry() {
		return m_packetRegistry;
	}
};