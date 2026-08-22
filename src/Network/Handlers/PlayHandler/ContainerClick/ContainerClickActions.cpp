#include "ContainerClickActions.hpp"
#include "Service/ServiceContainer.hpp"
#include "Logger/Logger.hpp"

namespace ContainerClick {
	int32_t memuSlotToInventorySlot(int32_t slot) {
		if (slot >= 36 && slot <= 44) return slot - 36; // hotbar
		if (slot >= 9 && slot <= 35) return slot;       // main inventory

		if (slot == 8) return 36;  // boots
		if (slot == 7) return 37;  // leggings
		if (slot == 6) return 38;  // chestplate
		if (slot == 5) return 39;  // helmet
		if (slot == 45) return 40; // offhand

		if (slot >= 0 && slot <= 4) return 41 + slot;   // crafting

		return -1;
	}

    void handlePickup(std::shared_ptr<Session> session, int16_t slot, int8_t button) {
        Logger::logInfo("Called Container Item Pickup Handler", "pickup");

        Player* player = session->getPlayer();
        InventoryComponent& inventory = player->getInventory();

        ItemStack& clicked = player->getMenuSlot(slot);
        ItemStack& carried = inventory.getCarriedItem();

        if (button == 0) {
            if (carried.isEmpty()) {
                carried = clicked;
                clicked = ItemStack{};
            }
            else if (clicked.isEmpty()) {
                clicked = carried;
                carried = ItemStack{};
            }
            else if (clicked.itemId == carried.itemId) {
                int temp = clicked.count;

                clicked.count += carried.count;

                auto clickedItemInfo = ServiceContainer::getItemRegistry().getItem(clicked.itemId);
                int clickedMaxStackSize = 64;

                if (clickedItemInfo) {
                    clickedMaxStackSize = clickedItemInfo->maxStackSize;
                }

                if (clickedMaxStackSize <= 0) {
                    clickedMaxStackSize = 64;
                }

                if (clicked.count > clickedMaxStackSize) {
                    clicked.count = clickedMaxStackSize;
                }

                carried.count -= clicked.count - temp;

                if (carried.count <= 0) {
                    carried = ItemStack{};
                }
            }
            else {
                std::swap(clicked, carried);
            }
        }
        else if (button == 1) {
            if (carried.isEmpty()) {
                carried = clicked;

                carried.count = (clicked.count + 1) / 2;
                clicked.count /= 2;

                if (clicked.count <= 0) {
                    clicked = ItemStack{};
                }
            }
            else if (clicked.isEmpty()) {
                clicked = carried;
                clicked.count = 1;

                carried.count -= 1;

                if (carried.count <= 0) {
                    carried = ItemStack{};
                }
            }
            else if (clicked.itemId == carried.itemId) {
                auto clickedItemInfo = ServiceContainer::getItemRegistry().getItem(clicked.itemId);
                int clickedMaxStackSize = 64;

                if (clickedItemInfo) {
                    clickedMaxStackSize = clickedItemInfo->maxStackSize;
                }

                if (clickedMaxStackSize <= 0) {
                    clickedMaxStackSize = 64;
                }

                if (clicked.count < clickedMaxStackSize) {
                    clicked.count += 1;
                    carried.count -= 1;

                    if (carried.count <= 0) {
                        carried = ItemStack{};
                    }
                }
            }
            else {
                std::swap(clicked, carried);
            }
        }
    }

	void handleQuickMove(std::shared_ptr<Session> session, int16_t slot, int8_t button) {

	}

	void handleSwap(std::shared_ptr<Session> session, int16_t slot, int8_t button) {

	}

	void handleClone(std::shared_ptr<Session> session, int16_t slot, int8_t button) {

	}

	void handleThrow(std::shared_ptr<Session> session, int16_t slot, int8_t button) {

	}

	void handleQuickCraft(std::shared_ptr<Session> session, int16_t slot, int8_t button) {

	}

	void handlePickupAll(std::shared_ptr<Session> session, int16_t slot, int8_t button) {

	}
}