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