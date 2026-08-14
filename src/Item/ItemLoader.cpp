#include "ItemLoader.hpp"
#include "ItemRegistry.hpp"
#include "FileSystem/FileJson.hpp"

bool ItemLoader::load(
	ItemRegistry& registry,
	const std::string& registriesPath
) {
	Json registries = JsonLoader::loadJson(registriesPath);

	if (registries.is_null()) {
		return false;
	}

	if (!registries.contains("minecraft:item"))
		return false;

	if (!registries["minecraft:item"].contains("entries"))
		return false;

	const Json& items = registries["minecraft:item"]["entries"];

	registry.reset(findMaxItemId(items));

	loadItems(registry, items);

	return true;
}

uint32_t ItemLoader::findMaxItemId(const Json& items) {
	uint32_t maxId = 0;

	for (const auto& [name, item] : items.items()) {
		uint32_t id = item["protocol_id"];

		if (id > maxId) {
			maxId = id;
		}
	}

	return maxId;
}

void ItemLoader::loadItems(
	ItemRegistry& registry,
	const Json& items
) {
	for (const auto& [name, item] : items.items()) {
		ItemInfo itemInfo;

		itemInfo.name = name;
		itemInfo.id = item["protocol_id"];

		if (name.starts_with("minecraft:")) {
			auto fileName = name.substr(10);
			auto path = "data/minecraft/components/item/" + fileName + ".json";

			Json comps = JsonLoader::loadJson(path);

			if (!comps.is_null()) {
				if (comps.contains("components")) {
					if (comps["components"].contains("minecraft:max_stack_size")) {
						itemInfo.maxStackSize = comps["components"]["minecraft:max_stack_size"];
					}
					itemInfo.components = comps["components"];
				}
				
			}
		}

		registry.registerItem(itemInfo);
	}
}
