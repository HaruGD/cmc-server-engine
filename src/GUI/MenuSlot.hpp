#pragma once

#include "MenuType.hpp"
#include "Common.h"

namespace MenuSlot {
	static int32_t menuToInventorySlot(MenuType type, int32_t slot) {
		switch (type) {
        case MenuType::Player:
            if (slot >= 36 && slot <= 44) return slot - 36; // hotbar
            if (slot >= 9 && slot <= 35) return slot;       // main

            if (slot == 8) return 36;  // boots
            if (slot == 7) return 37;  // leggings
            if (slot == 6) return 38;  // chestplate
            if (slot == 5) return 39;  // helmet
            if (slot == 45) return 40; // offhand

            if (slot >= 0 && slot <= 4) return 41 + slot; // crafting
            return -1;

        case MenuType::Generic9x1:
            if (slot >= 9 && slot <= 35) return slot;      // main
            if (slot >= 36 && slot <= 44) return slot - 36; // hotbar
            return -1;

        case MenuType::Generic9x2:
            if (slot >= 18 && slot <= 44) return slot - 9; // main
            if (slot >= 45 && slot <= 53) return slot - 45; // hotbar
            return -1;

        case MenuType::Generic9x3:
            if (slot >= 27 && slot <= 53) return slot - 18; // main
            if (slot >= 54 && slot <= 62) return slot - 54; // hotbar
            return -1;

        case MenuType::Generic9x4:
            if (slot >= 36 && slot <= 62) return slot - 27; // main
            if (slot >= 63 && slot <= 71) return slot - 63; // hotbar
            return -1;

        case MenuType::Generic9x5:
            if (slot >= 45 && slot <= 71) return slot - 36; // main
            if (slot >= 72 && slot <= 80) return slot - 72; // hotbar
            return -1;

        case MenuType::Generic9x6:
            if (slot >= 54 && slot <= 80) return slot - 45; // main
            if (slot >= 81 && slot <= 89) return slot - 81; // hotbar
            return -1;

        case MenuType::Furnace:
            if (slot >= 3 && slot <= 29) return slot + 6; // 3~29 -> 9~35
            if (slot >= 30 && slot <= 38) return slot - 30; // hotbar
            return -1;

		default:
			return -1;
		}
	}
}