#pragma once

#include "Common.h"

#include "Item/ItemInfo.hpp"
#include "Entity/Components.hpp"
#include "Entity/Player/Player.hpp"
#include "Service/ServiceContainer.hpp"

class Eventer {
public:
	void run(Player* player) {
		if (!m_executed || !player) {
			const auto stoneId = ServiceContainer::getItemRegistry().getItemId("minecraft:stone");

			ItemStack stack;
			stack.itemId = stoneId;
			stack.count = 16;

			player->getInventory().setSlot(0, stack);

			m_executed = true;
		}
	}

private:
	bool m_executed = false;
};