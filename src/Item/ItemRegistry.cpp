#include "ItemRegistry.hpp"

void ItemRegistry::registerItem(const ItemInfo& item) {
	if (item.id >= m_items.size()) {
		m_items.resize(item.id + 1);
	}

	m_stringToId[item.name] = item.id;
	m_items[item.id] = item;
}

const ItemInfo* ItemRegistry::getItem(uint16_t id) const {
	if (id >= m_items.size()) {
		return nullptr;
	}

	if (m_items[id].id == UINT16_MAX) {
		return nullptr;
	}

	return &m_items[id];
}

const ItemInfo* ItemRegistry::getItem(std::string_view name) const {
	uint16_t id = getItemId(name);

	return getItem(id);
}

uint16_t ItemRegistry::getItemId(std::string_view name) const {
	auto it = m_stringToId.find(std::string(name));

	if (it == m_stringToId.end()) {
		return UINT16_MAX;
	}

	return it->second;
}

void ItemRegistry::reset(uint32_t maxItemId) {
	m_items.clear();
	m_stringToId.clear();

	m_items.resize(maxItemId + 1);
}
