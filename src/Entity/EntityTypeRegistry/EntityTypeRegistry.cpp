#include "EntityTypeRegistry.hpp"

void EntityTypeRegistry::initialize(const nlohmann::json& registries) {
	const auto& entries = registries.at("minecraft:entity_type").at("entries");

	for (const auto& [name, data] : entries.items()) {
		EntityTypeInfo info;
		info.name = name;
		info.protocolId = data.at("protocol_id");

		m_byName.emplace(name, std::move(info));
	}
}

const EntityTypeInfo* EntityTypeRegistry::getEntityType(const std::string& name) const {
	auto it = m_byName.find(name);

	if (it == m_byName.end()) {
		return nullptr;
	}

	return &it->second;
}

EntityTypeInfo* EntityTypeRegistry::getEntityType(const std::string& name) {
	auto it = m_byName.find(name);

	if (it == m_byName.end()) {
		return nullptr;
	}

	return &it->second;
}