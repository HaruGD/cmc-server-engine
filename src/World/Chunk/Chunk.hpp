#pragma once

#include "Common.h"
#include "Block/BlockEntity.hpp"
#include <array>

class Chunk;

struct ChunkRuntimeInfo {
	std::unique_ptr<Chunk> chunk;

	int32_t loadReferences = 0;

	std::chrono::steady_clock::time_point unloadTime;
	bool unloadScheduled = false;

	bool saveInProgress = false;

	uint64_t revision = 0;
	uint64_t savedRevision = 0;
};

class ChunkSection {
private:
	std::array<uint16_t, 4096> m_blocks{};
	uint16_t m_nonAirBlockCount = 0;

public:
	static constexpr int SIZE = 16;
	static constexpr int BLOCK_COUNT = SIZE * SIZE * SIZE;

	ChunkSection();

	uint16_t getBlock(int x, int y, int z) const;
	void setBlock(int x, int y, int z, uint16_t blockId);

	uint16_t getNonAirBlockCount() const {
		return m_nonAirBlockCount;
	}

private:
	static constexpr int index(int x, int y, int z) {
		return (y << 8) | (z << 4) | x;
	}
};

class Chunk {
public:
	static constexpr int SECTION_COUNT = 24;

	Chunk(int32_t x, int32_t z, int32_t min_y);

	ChunkSection* getSection(int index);
	ChunkSection& getOrCreateSection(int index);

	uint16_t getBlock(int x, int y, int z) const;
	void setBlock(int x, int y, int z, uint16_t blockId);

	int32_t getX() const { return m_x; }
	int32_t getZ() const { return m_z; }
	int32_t getMinY() const { return m_minY; }

	void addBlockEntity(BlockEntity blockEntity);
	BlockEntity* getBlockEntity(int32_t x, int32_t y, int32_t z);
	std::vector<BlockEntity> getBlockEntities();
	void removeBlockEntity(int32_t x, int32_t y, int32_t z);

private:
	int32_t m_x;
	int32_t m_z;
	int32_t m_minY;

	std::array<std::unique_ptr<ChunkSection>, SECTION_COUNT> m_sections;
	std::vector<BlockEntity> m_blockEntities;
};

//class Chunk {
//public:
//	static constexpr int32_t MIN_Y = -64;
//	static constexpr int32_t MAX_Y = 319;
//
//	static constexpr int32_t SECTION_HEIGHT = 16;
//	static constexpr std::size_t SECTION_COUNT = 24;
//	static constexpr std::size_t BLOCKS_PER_SECTION = 4096;
//
//	static constexpr uint16_t AIR_BLOCK_STATE_ID = 0;
//
//public:
//	Chunk(int32_t chunkX, int32_t chunkZ);
//	~Chunk() = default;
//
//	Chunk(const Chunk&) = delete;
//	Chunk& operator=(const Chunk&) = delete;
//
//	Chunk(Chunk&&) noexcept = default;
//	Chunk& operator=(Chunk&&) noexcept = default;
//
//	[[nodiscard]] int32_t getChunkX() const noexcept;
//	[[nodiscard]] int32_t getChunkZ() const noexcept;
//
//	[[nodiscard]] uint16_t getBlock(
//		int32_t worldX,
//		int32_t worldY,
//		int32_t worldZ
//	) const noexcept;
//
//	bool setBlock(
//		int32_t worldX,
//		int32_t worldY,
//		int32_t worldZ,
//		uint16_t blockStateId
//	);
//
//	bool setBlock(
//		int32_t worldX,
//		int32_t worldY,
//		int32_t worldZ,
//		uint16_t blockStateId,
//		uint16_t blockEntityTypeId,
//		std::vector<uint8_t> blockEntityData
//	);
//
//	bool removeBlock(
//		int32_t worldX,
//		int32_t worldY,
//		int32_t worldZ
//	);
//
//	[[nodiscard]] BlockEntity* getBlockEntity(
//		int32_t worldX,
//		int32_t worldY,
//		int32_t worldZ
//	) noexcept;
//
//	[[nodiscard]] const BlockEntity* getBlockEntity(
//		int32_t worldX,
//		int32_t worldY,
//		int32_t worldZ
//	) const noexcept;
//
//	bool setBlockEntity(
//		int32_t worldX,
//		int32_t worldY,
//		int32_t worldZ,
//		uint16_t blockEntityTypeId,
//		std::vector<uint8_t> blockEntityData
//	);
//
//	bool removeBlockEntity(
//		int32_t worldX,
//		int32_t worldY,
//		int32_t worldZ
//	);
//
//	[[nodiscard]] bool hasSection(
//		std::size_t sectionIndex
//	) const noexcept;
//
//	[[nodiscard]] ChunkSection* getSection(
//		std::size_t sectionIndex
//	) noexcept;
//
//	[[nodiscard]] const ChunkSection* getSection(
//		std::size_t sectionIndex
//	) const noexcept;
//
//	[[nodiscard]] bool isDirty() const noexcept;
//	void markDirty() noexcept;
//	void clearDirty() noexcept;
//
//private:
//	[[nodiscard]] static bool isValidY(
//		int32_t worldY
//	) noexcept;
//
//	[[nodiscard]] static std::size_t calculateSectionIndex(
//		int32_t worldY
//	) noexcept;
//
//	[[nodiscard]] static uint16_t calculateBlockIndex(
//		int32_t worldX,
//		int32_t worldY,
//		int32_t worldZ
//	) noexcept;
//
//	ChunkSection& getOrCreateSection(
//		std::size_t sectionIndex
//	);
//
//	[[nodiscard]] BlockEntity* findBlockEntity(
//		ChunkSection& section,
//		uint16_t blockIndex
//	) noexcept;
//
//	[[nodiscard]] const BlockEntity* findBlockEntity(
//		const ChunkSection& section,
//		uint16_t blockIndex
//	) const noexcept;
//
//	bool addOrReplaceBlockEntity(
//		ChunkSection& section,
//		uint16_t blockIndex,
//		uint16_t blockEntityTypeId,
//		std::vector<uint8_t> blockEntityData
//	);
//
//	bool removeBlockEntityInternal(
//		ChunkSection& section,
//		uint16_t blockIndex
//	);
//
//	void tryRemoveEmptySection(
//		std::size_t sectionIndex
//	);
//
//private:
//	int32_t m_chunkX;
//	int32_t m_chunkZ;
//
//	std::array<
//		std::unique_ptr<ChunkSection>,
//		SECTION_COUNT
//	> m_sections{};
//
//	bool m_dirty = false;
//};