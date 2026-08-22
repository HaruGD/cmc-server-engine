#pragma once
#include <cstdint>

namespace ConfigPacket {
    // Clientbound (S -> C)
    constexpr int32_t COOKIE_REQUEST = 0x00;
    constexpr int32_t PLUGIN_MESSAGE = 0x01;
    constexpr int32_t DISCONNECT = 0x02;
    constexpr int32_t FINISH_CONFIGURATION = 0x03;
    constexpr int32_t KEEP_ALIVE = 0x04;
    constexpr int32_t PING = 0x05;
    constexpr int32_t RESET_CHAT = 0x06;
    constexpr int32_t REGISTRY_DATA = 0x07;
    constexpr int32_t FEATURE_FLAGS = 0x0C;
    constexpr int32_t UPDATE_TAGS = 0x0D;

    // Serverbound (C -> S)
    constexpr int32_t CLIENT_INFORMATION = 0x00;
    constexpr int32_t ACK_FINISH_CONFIGURATION = 0x03;
}

namespace PlayPacket {
    // Clientbound (S -> C)

    constexpr int32_t CHUNK_BATCH_FINISHED = 0x0B;
    constexpr int32_t CHUNK_BATCH_START = 0x0C;

    constexpr int32_t GAME_EVENT = 0x26;

    constexpr int32_t CHUNK_DATA_AND_UPDATE_LIGHT = 0x2D;
    constexpr int32_t LOGIN = 0x31;

    constexpr int32_t SYNCHRONIZE_PLAYER_POSITION = 0x48;

    constexpr int32_t SET_CHUNK_CACHE_CENTER = 0x5E;
    constexpr int32_t SET_DEFAULT_SPAWN_POSITION = 0x61;

    constexpr int32_t FORGET_LEVEL_CHUNK = 0x25;

    constexpr int32_t CONTAINER_SET_CONTENT = 0x12;
    constexpr int32_t SET_PLAYER_INVENTORY = 0x6C;
    constexpr int32_t CONTAINER_CLICK = 0x12;
}

namespace ServerboundPlayPacket {
    constexpr uint32_t KEEP_ALIVE = 0x1C;

    constexpr int32_t PLAYER_POSITION = 0x1E;
    constexpr int32_t PLAYER_POSITION_ROTATION = 0x1F;
    constexpr int32_t PLAYER_ROTATION = 0x20;

    constexpr int32_t PLAYER_ABILITIES = 0x28;

    //--------------- Block -----------------

    constexpr int32_t PLAYER_ACTION = 0x29;
}

namespace ClientboundPlayPacket {
    constexpr uint32_t KEEP_ALIVE = 0x2C;

    constexpr int32_t PLAYER_ABILITIES = 0x40;
}