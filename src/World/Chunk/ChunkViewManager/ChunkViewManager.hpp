#pragma once

#include "Common.h"
#include <unordered_set>

class Player;

struct PlayerViewState {
    int32_t chunkX;
    int32_t chunkZ;
    int32_t viewDistance;

    std::unordered_set<uint64_t> sentChunks;
};

class ChunkViewManager {
public:
    std::unordered_set<uint64_t> calculateRequiredChunks(int32_t centerX, int32_t centerZ, int32_t viewDistance);

    void updatePlayerView(Player* player);
    void removePlayer(Player* player);

private:
    static uint64_t makeKey(int32_t x, int32_t z);
    std::pair<int32_t, int32_t> unpackKey(uint64_t key);

    std::unordered_map<int32_t, PlayerViewState> m_playerViews;
};