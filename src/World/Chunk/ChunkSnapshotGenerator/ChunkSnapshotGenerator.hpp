#pragma once

#include "Common.h"
#include "Block/BlockEntity.hpp"
#include <array>

class Chunk;

struct ChunkSectionSnapshot {
	bool present = false;

	uint16_t nonAirBlockCount = 0;

	std::array<uint16_t, 4096> blocks{};
};

struct ChunkSnapshot {
	int32_t x = 0;
	int32_t z = 0;
	int32_t minY = -64;

	std::vector<ChunkSectionSnapshot> sections;
	std::vector<BlockEntity> blockEntities;
};

class ChunkSnapshotGenerator {
public:
	static ChunkSnapshot generate(Chunk& chunk);
};