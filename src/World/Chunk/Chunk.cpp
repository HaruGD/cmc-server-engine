#include "Chunk.hpp"
#include "Service/ServiceContainer.hpp"

// ---------------------- ChunkSection ----------------------

ChunkSection::ChunkSection() {
	auto air = ServiceContainer::getBlockRegistry()
		.getBlockId("minecraft:air");

	m_blocks.fill(air);
}

uint16_t ChunkSection::getBlock(int x, int y, int z) const {
	return m_blocks[index(x, y, z)];
}

void ChunkSection::setBlock(int x, int y, int z, uint16_t blockId) {
	static const auto air =
		ServiceContainer::getBlockRegistry()
		.getBlockId("minecraft:air");

	auto& old = m_blocks[index(x, y, z)];

	if (old == air && blockId != air)
		++m_nonAirBlockCount;
	else if (old != air && blockId == air)
		--m_nonAirBlockCount;

	old = blockId;
}

// ---------------------- Chunk ----------------------

Chunk::Chunk(int32_t x, int32_t z, int32_t min_y)
	: m_x(x), m_z(z), m_minY(min_y) {}

ChunkSection* Chunk::getSection(int index) {
	return m_sections[index].get();
}

ChunkSection& Chunk::getOrCreateSection(int index) {
	if (!m_sections[index]) {
		m_sections[index] = std::make_unique<ChunkSection>();
	}

	return *m_sections[index];
}

uint16_t Chunk::getBlock(int x, int y, int z) const {
    static const uint16_t air =
        ServiceContainer::getBlockRegistry()
        .getBlockId("minecraft:air");

    int adjustedY = y - m_minY;

    if (adjustedY < 0) {
        return air;
    }

    int sectionIndex = adjustedY >> 4;
    int localY = adjustedY & 15;

    if (sectionIndex >= SECTION_COUNT) {
        return air;
    }

    const auto& section = m_sections[sectionIndex];

    if (!section) {
        return air;
    }

    return section->getBlock(x, localY, z);
}

void Chunk::setBlock(int x, int y, int z, uint16_t blockId) {
    static const uint16_t air =
        ServiceContainer::getBlockRegistry()
        .getBlockId("minecraft:air");

    int adjustedY = y - m_minY;

    if (adjustedY < 0) {
        return;
    }

    int sectionIndex = adjustedY >> 4;
    int localY = adjustedY & 15;

    if (sectionIndex >= SECTION_COUNT) {
        return;
    }

    auto* section = getSection(sectionIndex);

    if (!section) {
        if (blockId == air) {
            return;
        }

        section = &getOrCreateSection(sectionIndex);
    }

    section->setBlock(x, localY, z, blockId);
}

void Chunk::addBlockEntity(BlockEntity blockEntity) {
    for (auto& existing : m_blockEntities) {
        if (existing.x == blockEntity.x && existing.y == blockEntity.y && existing.z == blockEntity.z) {
            existing = blockEntity;
            return;
        }
    }

    m_blockEntities.push_back(std::move(blockEntity));
}

BlockEntity* Chunk::getBlockEntity(int32_t x, int32_t y, int32_t z) {
    for (auto& blockEntity : m_blockEntities) {
        if (blockEntity.x == x && blockEntity.y == y && blockEntity.z == z) {
            return &blockEntity;
        }
    }

    return nullptr;
}

void Chunk::removeBlockEntity(int32_t x, int32_t y, int32_t z) {
    std::erase_if(
        m_blockEntities,
        [x, y, z](const BlockEntity& blockEntity) {
            return blockEntity.x == x &&
                blockEntity.y == y &&
                blockEntity.z == z;
        }
    );
}

std::vector<BlockEntity> Chunk::getBlockEntities() {
    return m_blockEntities;
}