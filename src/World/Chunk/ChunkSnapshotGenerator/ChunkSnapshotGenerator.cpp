#include "ChunkSnapshotGenerator.hpp"
#include "World/Chunk/Chunk.hpp"

ChunkSnapshot ChunkSnapshotGenerator::generate(Chunk& chunk) {
	ChunkSnapshot snapshot;

	snapshot.x = chunk.getX();
	snapshot.z = chunk.getZ();
	snapshot.minY = chunk.getMinY();

	snapshot.sections.resize(chunk.SECTION_COUNT);

	for (int32_t i = 0; i < chunk.SECTION_COUNT; ++i) {
		const ChunkSection* section = chunk.getSection(i);

		if (!section) {
			continue;
		}

		auto& output = snapshot.sections[i];
		output.present = true;

		for (int y = 0; y < 16; ++y) {
			for (int z = 0; z < 16; ++z) {
				for (int x = 0; x < 16; ++x) {
					int index = (y << 8) | (z << 4) | x;

					output.blocks[index] = section->getBlock(x, y, z);
				}
			}
		}

		output.nonAirBlockCount = section->getNonAirBlockCount();
	}

	snapshot.blockEntities = chunk.getBlockEntities();

	return snapshot;
}