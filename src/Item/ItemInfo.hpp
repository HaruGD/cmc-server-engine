#pragma once

#include "Common.h"
#include <nlohmann/json.hpp>

struct ItemInfo {
	uint16_t id = UINT16_MAX;
	std::string name = "minecraft:test_name";

	uint32_t maxStackSize = 64;

	nlohmann::json components;
};

struct ItemStack {
	uint16_t itemId = UINT16_MAX;
	uint32_t count = 0;
	uint32_t durability = 0;
};