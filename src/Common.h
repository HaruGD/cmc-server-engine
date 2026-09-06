#pragma once

// Standard Libraries
#include <cstdint>
#include <memory>
#include <string>
#include <vector>
#include <unordered_map>
#include <optional>
#include <utility>
#include <chrono>
#include <functional>
#include <algorithm>
#include <limits>
#include <cassert>

// SessionState
enum class SessionState {
	HANDSHAKE,
	STATUS,
	LOGIN,
	CONFIGURATION,
	PLAY
};

enum class PacketDirection {
	ServerBound,
	ClientBound
};

struct BlockPos {
	int32_t x = 0;
	int32_t y = 0;
	int32_t z = 0;
};