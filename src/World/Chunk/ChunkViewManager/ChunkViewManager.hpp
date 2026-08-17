#pragma once

#include "Common.h"
#include "World/Chunk/ChunkSendWorker/ChunkSendWorker.hpp"
#include <unordered_set>

class Player;

struct PlayerViewState {
    int32_t chunkX = 0;
    int32_t chunkZ = 0;
    int32_t viewDistance = 0;

    std::unordered_set<uint64_t> sentChunks;
    std::unordered_set<uint64_t> pendingChunks;
};

class ChunkViewManager {
public:
    std::unordered_set<uint64_t> calculateRequiredChunks(int32_t centerX, int32_t centerZ, int32_t viewDistance);

    void updatePlayerView(Player* player);
    void removePlayer(Player* player);

    void start();
    void tick();

private:
    void processSendResults();

    static uint64_t makeKey(int32_t x, int32_t z);
    std::pair<int32_t, int32_t> unpackKey(uint64_t key);

    std::unordered_map<int32_t, PlayerViewState> m_playerViews;

    ChunkSendWorker m_chunkSendWorker;
};