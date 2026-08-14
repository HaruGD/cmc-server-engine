#pragma once

// Standard Libraries
#include <iostream>
#include <memory>
#include <vector>
#include <fstream>
#include <cstdint>
#include <stdexcept>
#include <cstring>
#include <filesystem>
#include <deque>
#include <unordered_map>
#include <unordered_set>
#include <shared_mutex>
#include <algorithm>
#include <optional>
#include <mutex>
#include <any>
#include <typeindex>
#include <cassert>
#include <functional>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <utility>
#include <limits>
#include <queue>
#include <condition_variable>
#include <conio.h>
#include <charconv>

// Asio Library
#include <asio.hpp>

// Nlohmann Json Library
#include <nlohmann/json.hpp>

// SessionState
enum class SessionState {
	HANDSHAKE,
	STATUS,
	LOGIN,
	CONFIGURATION,
	PLAY
};