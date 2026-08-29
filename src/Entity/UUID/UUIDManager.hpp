#pragma once

#include "Common.h"
#include <random>
#include <cstdio>

class UUIDManager {
public:
	std::string getRandomUUID() {
        static thread_local std::mt19937_64 rng(std::random_device{}());

        std::uniform_int_distribution<uint64_t> dist;

        uint64_t a = dist(rng);
        uint64_t b = dist(rng);

        // UUID v4
        a = (a & 0xFFFFFFFFFFFF0FFFULL) | 0x0000000000004000ULL;
        b = (b & 0x3FFFFFFFFFFFFFFFULL) | 0x8000000000000000ULL;

        char buffer[37];

        std::snprintf(
            buffer,
            sizeof(buffer),
            "%08x-%04x-%04x-%04x-%012llx",
            static_cast<uint32_t>(a >> 32),
            static_cast<uint16_t>(a >> 16),
            static_cast<uint16_t>(a),
            static_cast<uint16_t>(b >> 48),
            static_cast<unsigned long long>(b & 0x0000FFFFFFFFFFFFULL)
        );

        return buffer;
	}
};