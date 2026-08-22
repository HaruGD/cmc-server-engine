#pragma once

#include "Common.h"

struct ItemStack;

class Container {
public:
	virtual ~Container() = default;

	virtual ItemStack& getSlot(int32_t slot) = 0;
	virtual int32_t getSlotCount() const = 0;
};