#pragma once

#include "Entity/EntityTypeInfo.hpp"
#include <nlohmann/json.hpp>

class EntityTypeRegistry {
public:
	void initialize(const nlohmann::json& registries);

	const EntityTypeInfo* getEntityType(const std::string& name) const;
	EntityTypeInfo* getEntityType(const std::string& name);

private:
	std::unordered_map<std::string, EntityTypeInfo> m_byName;
};