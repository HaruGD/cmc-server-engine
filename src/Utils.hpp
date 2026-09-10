#pragma once

#include "Types.hpp"
#include <array>
#include <string>

class Utils {
public:
	static uint64_t packInt32Pair(int32_t high, int32_t low) {
		return (static_cast<uint64_t>(static_cast<uint32_t>(high)) << 32) | static_cast<uint32_t>(low);
	}

	static int32_t unpackHighInt32(uint64_t value) {
		return static_cast<int32_t>(value >> 32);
	}

	static int32_t unpackLowInt32(uint64_t value) {
		return static_cast<int32_t>(value & 0xFFFFFFFF);
	}

	static std::string uuidToString(const std::array<uint8_t, 16>& uuid) {
		static constexpr char hex[] = "0123456789abcdef";

		std::string result;
		result.reserve(36);

		for (std::size_t i = 0; i < uuid.size(); ++i) {
			if (i == 4 || i == 6 || i == 8 || i == 10) result.push_back('-');

			result.push_back(hex[(uuid[i] >> 4) & 0x0F]);
			result.push_back(hex[uuid[i] & 0x0F]);
		}

		return result;
	}

	//static bool isNumber(const std::string& str) {
	//	if (str.empty()) return false;

	//	double value;
	//	auto [ptr, ec] = std::from_chars(str.data(), str.data() + str.size(), value);

	//	return ec == std::errc{} && ptr == str.data() + str.size();
	//}
};