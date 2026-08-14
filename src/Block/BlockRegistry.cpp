#include "BlockRegistry.hpp"

void BlockRegistry::registerBlock(const BlockInfo& block) {
	if (block.id >= m_blocks.size()) {
		m_blocks.resize(block.id + 1);
	}

	m_stringToId[block.name] = block.defaultState;
	m_blocks[block.id] = block;
}

const BlockInfo* BlockRegistry::getBlock(uint16_t id) const {
	if (id >= m_blocks.size()) {
		return nullptr;
	}

	if (m_blocks[id].id == UINT16_MAX) {
		return nullptr;
	}

	return &m_blocks[id];
}

const BlockInfo* BlockRegistry::getBlock(std::string_view name) const {
	uint16_t id = getBlockId(name);

	return getBlock(id);
}

uint16_t BlockRegistry::getBlockId(std::string_view name) const {
	auto it = m_stringToId.find(std::string(name));

	if (it == m_stringToId.end()) {
		return UINT16_MAX;
	}

	return it->second;
}

void BlockRegistry::reset(uint32_t maxBlockId) {
	m_blocks.clear();
	m_stringToId.clear();

	m_blocks.resize(maxBlockId + 1);
}
