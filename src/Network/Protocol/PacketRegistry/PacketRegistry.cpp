#include "PacketRegistry.hpp"

PacketDirectionRegistry& PacketRegistry::getRegistryForState(SessionState state) {
	switch (state) {
	case SessionState::HANDSHAKE:
		return m_handshake;
		break;

	case SessionState::STATUS:
		return m_status;
		break;

	case SessionState::LOGIN:
		return m_login;
		break;

	case SessionState::CONFIGURATION:
		return m_configuration;
		break;

	case SessionState::PLAY:
		return m_play;
		break;
	}
}

void PacketRegistry::initializeRegistryForState(const nlohmann::json& json, SessionState state) {
	auto& registry = getRegistryForState(state);

	if (json.contains("serverbound")) {
		const auto& serverBoundRegistries = json["serverbound"];

		for (auto& [name, data] : serverBoundRegistries.items()) {
			registry.serverbound[name] = data.at("protocol_id").get<int32_t>();
		}
	}

	if (json.contains("clientbound")) {
		const auto& clientBoundRegistries = json["clientbound"];

		for (auto& [name, data] : clientBoundRegistries.items()) {
			registry.clientbound[name] = data.at("protocol_id").get<int32_t>();
		}
	}
}

void PacketRegistry::initialize(const nlohmann::json& json) {
	if (json.contains("handshake")) initializeRegistryForState(json["handshake"], SessionState::HANDSHAKE);
	if (json.contains("status")) initializeRegistryForState(json["status"], SessionState::STATUS);
	if (json.contains("login")) initializeRegistryForState(json["login"], SessionState::LOGIN);
	if (json.contains("configuration")) initializeRegistryForState(json["configuration"], SessionState::CONFIGURATION);
	if (json.contains("play")) initializeRegistryForState(json["play"], SessionState::PLAY);
}

int32_t PacketRegistry::getPacketId(const std::string& packetName, PacketDirection direction, SessionState state) {
	PacketDirectionRegistry& packetRegistry = getRegistryForState(state);

	auto& registry = direction == PacketDirection::ClientBound
		? packetRegistry.clientbound : packetRegistry.serverbound;
	
	auto it = registry.find(packetName);

	if (it == registry.end()) {
		return -1;
	}

	return it->second;
}