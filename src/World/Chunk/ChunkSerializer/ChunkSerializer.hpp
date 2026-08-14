#pragma once

#include "Common.h"

class Chunk;
class ChunkSection;

struct SerializedPalette {
    uint8_t bitsPerEntry = 0;
    std::vector<uint32_t> palette;
    std::vector<uint64_t> data;
};

struct SerializedChunkSection {
    uint16_t nonAirBlockCount = 0;

    SerializedPalette blockStates;
    SerializedPalette biomes;
};

struct SerializedChunk {
    int32_t x = 0;
    int32_t z = 0;

    std::vector<SerializedChunkSection> sections;
};

class ChunkSerializer {
private:
    static SerializedPalette createBlockPalette(const ChunkSection& section);
    static SerializedChunkSection serializeChunkSection(const ChunkSection& section);
    static SerializedPalette createBiomePalette(const ChunkSection& section);

public:
    static SerializedChunk serialize(Chunk& chunk);
};