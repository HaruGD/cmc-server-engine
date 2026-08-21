#pragma once

#include "Common.h"
#include "Item/DynamicContainer/DynamicContainer.hpp"
#include <nlohmann/json.hpp>

struct ItemInfo {
	uint16_t id = UINT16_MAX;
	std::string name = "minecraft:test_name";

	uint32_t maxStackSize = 64;

	nlohmann::json components;
};

struct ItemStack {
	int32_t itemId = -1;
	int32_t count = 0;

	DynamicContainer components;

	bool isEmpty() const {
		return itemId < 0 || count <= 0;
	}
};
