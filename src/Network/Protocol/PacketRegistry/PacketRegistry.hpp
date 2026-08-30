#pragma once

#include "Common.h"
#include <nlohmann/json.hpp>

struct PacketDirectionRegistry {
	std::unordered_map<std::string, int32_t> serverbound;
	std::unordered_map<std::string, int32_t> clientbound;
};

enum class PacketDirection {
	ServerBound,
	ClientBound
};

class PacketRegistry {
public:
	void initialize(const nlohmann::json& json);

	int32_t getPacketId(const std::string& packetName, PacketDirection direction, SessionState state);

private:
	PacketDirectionRegistry& getRegistryForState(SessionState state);
	void initializeRegistryForState(const nlohmann::json& json, SessionState state);

	PacketDirectionRegistry m_handshake;
	PacketDirectionRegistry m_status;
	PacketDirectionRegistry m_login;
	PacketDirectionRegistry m_configuration;
	PacketDirectionRegistry m_play;
};