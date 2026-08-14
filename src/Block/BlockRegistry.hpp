#pragma once

#include "BlockInfo.hpp"

class BlockRegistry {
private:
	std::vector<BlockInfo> m_blocks;
	std::unordered_map<std::string, uint16_t> m_stringToId;

public:
	BlockRegistry() = default;
	~BlockRegistry() = default;

	BlockRegistry(const BlockRegistry&) = delete;
	BlockRegistry& operator=(const BlockRegistry&) = delete;

	void registerBlock(const BlockInfo& block);
	const BlockInfo* getBlock(uint16_t id) const;
	const BlockInfo* getBlock(std::string_view name) const;
	uint16_t getBlockId(std::string_view name) const;

	void reset(uint32_t maxBlockStateId);
};