#pragma once

#include "Common.h"
#include <nbt_cpp/NBT_ALL.hpp>

struct BlockEntity {
	int32_t x = 0;
	int32_t y = 0;
	int32_t z = 0;

	std::string type;
	NBT_Type::Compound data;
};