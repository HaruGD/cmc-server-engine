#pragma once

#include "Common.h"
#include <nlohmann/json.hpp>

struct BlockPropertyInfo {
	std::string name;

	std::vector<std::string> values;
};

struct BlockInfo {
	uint16_t id = 65535;

	std::string name;

	nlohmann::json definition;
	
	std::vector<BlockPropertyInfo> properties;
	nlohmann::json state;

	uint16_t defaultState = 0;
};