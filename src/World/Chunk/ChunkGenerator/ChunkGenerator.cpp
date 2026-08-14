#include "ChunkGenerator.hpp"
#include "World/Chunk/Chunk.hpp"
#include "Service/ServiceContainer.hpp"

void ChunkGenerator::generate(Chunk& chunk) {
	auto& registry = ServiceContainer::getBlockRegistry();

	const auto bedrock = registry.getBlockId("minecraft:bedrock");
	const auto dirt = registry.getBlockId("minecraft:dirt");
	const auto grass = registry.getBlockId("minecraft:grass_block");

	for (int x = 0; x < 16; ++x) {
		for (int z = 0; z < 16; ++z) {
			chunk.setBlock(x, -64, z, bedrock);

			chunk.setBlock(x, -63, z, dirt);
			chunk.setBlock(x, -62, z, dirt);
			chunk.setBlock(x, -61, z, dirt);

			chunk.setBlock(x, -60, z, grass);
		}
	}
}