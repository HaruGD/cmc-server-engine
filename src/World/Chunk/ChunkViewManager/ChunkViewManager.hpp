#pragma once

#include "Common.h"

class Player;

struct PlayerViewState {
    int32_t chunkX;
    int32_t chunkZ;
    int32_t viewDistance;
};

class ChunkViewManager {
public:
    void updatePlayerView(Player* player);
    void removePlayer(Player* player);

private:
    bool contains(
        int32_t centerX, int32_t centerZ,
        int32_t viewDistance,
        int32_t chunkX, int32_t chunkZ);

    std::unordered_map<int32_t, PlayerViewState> m_playerViews;
};