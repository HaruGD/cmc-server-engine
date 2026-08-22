#pragma once

#include "MenuType.hpp"
#include "Common.h"
#include "Container/Container.hpp"

struct OpenMenu {
	MenuType type = MenuType::Player;
	int32_t containerId = 0;
	Container* container = nullptr;
};