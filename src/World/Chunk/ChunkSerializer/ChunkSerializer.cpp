#include "ChunkSerializer.hpp"
#include "World/Chunk/Chunk.hpp"
#include "Service/ServiceContainer.hpp"
#include "World/Chunk/ChunkSnapshotGenerator/ChunkSnapshotGenerator.hpp"

SerializedPalette ChunkSerializer::createBlockPalette(const ChunkSection& section) {
    SerializedPalette result;

    std::unordered_map<uint16_t, uint32_t> paletteLookup;
    std::vector<uint32_t> indices(ChunkSection::BLOCK_COUNT);

    int index = 0;

    for (int y = 0; y < 16; ++y) {
        for (int z = 0; z < 16; ++z) {
            for (int x = 0; x < 16; ++x) {
                uint16_t blockId = section.getBlock(x, y, z);

                auto it = paletteLookup.find(blockId);

                uint32_t paletteIndex;

                if (it == paletteLookup.end()) {
                    paletteIndex =
                        static_cast<uint32_t>(result.palette.size());

                    result.palette.push_back(blockId);
                    paletteLookup.emplace(blockId, paletteIndex);
                }
                else {
                    paletteIndex = it->second;
                }

                indices[index++] = paletteIndex;
            }
        }
    }

    // 2. 섹션 전체가 같은 블록이면 single-value palette
    if (result.palette.size() == 1) {
        result.bitsPerEntry = 0;
        return result;
    }

    // 3. 필요한 bit 수 계산
    uint8_t bits = 0;
    uint32_t valueCount =
        static_cast<uint32_t>(result.palette.size() - 1);

    while (valueCount > 0) {
        ++bits;
        valueCount >>= 1;
    }

    // Minecraft block-state local palette 최소 4비트
    if (bits < 4) {
        bits = 4;
    }

    result.bitsPerEntry = bits;

    // 4. 하나의 uint64_t에 들어가는 엔트리 수
    const uint32_t valuesPerLong = 64 / bits;

    const uint32_t longCount =
        (ChunkSection::BLOCK_COUNT + valuesPerLong - 1)
        / valuesPerLong;

    result.data.resize(longCount, 0);

    // 5. palette index 비트 패킹
    for (uint32_t i = 0;
        i < ChunkSection::BLOCK_COUNT;
        ++i)
    {
        const uint32_t longIndex = i / valuesPerLong;
        const uint32_t indexInLong = i % valuesPerLong;
        const uint32_t bitOffset = indexInLong * bits;

        result.data[longIndex] |=
            static_cast<uint64_t>(indices[i]) << bitOffset;
    }

    return result;
}

SerializedPalette ChunkSerializer::createBiomePalette(const ChunkSection& section) {
    SerializedPalette result;

    result.bitsPerEntry = 0;
    result.palette.push_back(0);

    return result;
}

SerializedChunkSection ChunkSerializer::serializeChunkSection(const ChunkSection& section) {
    SerializedChunkSection result;

    result.nonAirBlockCount = section.getNonAirBlockCount();

    result.blockStates = createBlockPalette(section);
    result.biomes = createBiomePalette(section);

    return result;
}

SerializedChunk ChunkSerializer::serialize(Chunk& chunk) {
    SerializedChunk result;

    result.x = chunk.getX();
    result.z = chunk.getZ();

    result.sections.reserve(Chunk::SECTION_COUNT);

    for (int i = 0; i < Chunk::SECTION_COUNT; ++i) {
        ChunkSection* section =
            chunk.getSection(i);

        if (section) {
            result.sections.push_back(
                serializeChunkSection(*section)
            );
        }
        else {
            SerializedChunkSection emptySection;

            emptySection.nonAirBlockCount = 0;

            // air single-value palette
            static const uint16_t air =
                ServiceContainer::getBlockRegistry()
                .getBlockId("minecraft:air");

            emptySection.blockStates.bitsPerEntry = 0;
            emptySection.blockStates.palette.push_back(air);

            // biome ID 0 single-value
            emptySection.biomes.bitsPerEntry = 0;
            emptySection.biomes.palette.push_back(0);

            result.sections.push_back(
                std::move(emptySection)
            );
        }
    }

    return result;
}

SerializedChunk ChunkSerializer::serialize(ChunkSnapshot& snapshot) {
    SerializedChunk result;

    result.x = snapshot.x;
    result.z = snapshot.z;

    result.sections.reserve(snapshot.sections.size());

    for (const auto& section : snapshot.sections) {
        if (section.present) {
            result.sections.push_back(
                serializeChunkSection(section)
            );
        }
        else {
            SerializedChunkSection emptySection;

            emptySection.nonAirBlockCount = 0;

            static const uint16_t air =
                ServiceContainer::getBlockRegistry()
                .getBlockId("minecraft:air");

            emptySection.blockStates.bitsPerEntry = 0;
            emptySection.blockStates.palette.push_back(air);

            emptySection.biomes.bitsPerEntry = 0;
            emptySection.biomes.palette.push_back(0);

            result.sections.push_back(
                std::move(emptySection)
            );
        }
    }

    return result;
}

SerializedChunkSection ChunkSerializer::serializeChunkSection(const ChunkSectionSnapshot& section) {
    SerializedChunkSection result;

    result.nonAirBlockCount =
        section.nonAirBlockCount;

    result.blockStates =
        createBlockPalette(section);

    result.biomes =
        createBiomePalette(section);

    return result;
}

SerializedPalette ChunkSerializer::createBlockPalette(const ChunkSectionSnapshot& section) {
    SerializedPalette result;

    std::unordered_map<uint16_t, uint32_t> paletteLookup;
    std::vector<uint32_t> indices(ChunkSection::BLOCK_COUNT);

    for (uint32_t i = 0; i < ChunkSection::BLOCK_COUNT; ++i) {
        uint16_t blockId = section.blocks[i];

        auto it = paletteLookup.find(blockId);
        uint32_t paletteIndex;

        if (it == paletteLookup.end()) {
            paletteIndex = static_cast<uint32_t>(result.palette.size());
            result.palette.push_back(blockId);
            paletteLookup.emplace(blockId, paletteIndex);
        }
        else {
            paletteIndex = it->second;
        }

        indices[i] = paletteIndex;
    }

    if (result.palette.size() == 1) {
        result.bitsPerEntry = 0;
        return result;
    }

    uint8_t bits = 0;
    uint32_t valueCount = static_cast<uint32_t>(result.palette.size() - 1);

    while (valueCount > 0) {
        ++bits;
        valueCount >>= 1;
    }

    if (bits < 4) {
        bits = 4;
    }

    result.bitsPerEntry = bits;

    const uint32_t valuesPerLong = 64 / bits;
    const uint32_t longCount = (ChunkSection::BLOCK_COUNT + valuesPerLong - 1) / valuesPerLong;

    result.data.resize(longCount, 0);

    for (uint32_t i = 0; i < ChunkSection::BLOCK_COUNT; ++i) {
        const uint32_t longIndex = i / valuesPerLong;
        const uint32_t indexInLong = i % valuesPerLong;
        const uint32_t bitOffset = indexInLong * bits;

        result.data[longIndex] |= static_cast<uint64_t>(indices[i]) << bitOffset;
    }

    return result;
}

SerializedPalette ChunkSerializer::createBiomePalette(const ChunkSectionSnapshot& section) {
    SerializedPalette result;

    result.bitsPerEntry = 0;
    result.palette.push_back(0);

    return result;
}