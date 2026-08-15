#pragma once

#include "Common.h"
#include <nlohmann/json.hpp>

using Json = nlohmann::json;

class ItemRegistry;

class ItemLoader {
public:
	static bool load(
		ItemRegistry& registry,
		const std::string& registriesPath
	);

private:
    static uint32_t findMaxItemId(const Json& registries);

    static void loadItems(
        ItemRegistry& registry,
        const Json& items
    );
};