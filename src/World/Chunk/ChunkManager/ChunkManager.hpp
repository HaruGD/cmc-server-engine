#pragma once

#include "Common.h"
#include "World/Chunk/Chunk.hpp"
#include "World/Chunk/ChunkGenerator/ChunkGenerator.hpp"
#include "World/Chunk/ChunkLoadWorker/ChunkLoadWorker.hpp"
#include <unordered_set>

class Player;

struct PlayerLoadState {
	int32_t chunkX;
	int32_t chunkZ;
	int32_t loadRadius;
};

class ChunkManager {
private:
	std::unordered_map<uint64_t, ChunkRuntimeInfo> m_chunks;
	std::unordered_map<int32_t, PlayerLoadState> m_playerLoadStates;
	std::unordered_set<uint64_t> m_loadingChunks;

	static uint64_t makeKey(int32_t x, int32_t z);

	ChunkGenerator m_chunkGenerator;

	ChunkLoadWorker m_loadWorker;

public:
	void start();
	void shutdown();

	void requestChunkLoad(int32_t x, int32_t z);
	void processLoadResults();

	Chunk* getChunk(int32_t x, int32_t z);
	Chunk& loadChunk(int32_t x, int32_t z);
	bool isChunkLoaded(int32_t x, int32_t z) const;
	void unloadChunk(int32_t x, int32_t z);

	void updatePlayerLoadArea(Player* player);
	void removePlayer(Player* player);

	void tick();
};