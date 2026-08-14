#pragma once

#include "ItemInfo.hpp"

class ItemRegistry {
private:
	std::vector<ItemInfo> m_items;
	std::unordered_map<std::string, uint16_t> m_stringToId;

public:
	ItemRegistry() = default;
	~ItemRegistry() = default;

	ItemRegistry(const ItemRegistry&) = delete;
	ItemRegistry& operator=(const ItemRegistry&) = delete;

	void registerItem(const ItemInfo& item);
	const ItemInfo* getItem(uint16_t id) const;
	const ItemInfo* getItem(std::string_view name) const;
	uint16_t getItemId(std::string_view name) const;

	void reset(uint32_t maxItemId);
};