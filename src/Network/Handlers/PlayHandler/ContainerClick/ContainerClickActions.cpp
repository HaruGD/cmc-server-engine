#include "ContainerClickActions.hpp"
#include "Service/ServiceContainer.hpp"
#include "Logger/Logger.hpp"

namespace ContainerClick {
    void handlePickup(std::shared_ptr<Session> session, int16_t slot, int8_t button) {
        Logger::logInfo("Called Container Item Pickup Handler", "pickup");

        Player* player = session->getPlayer();
        InventoryComponent& inventory = player->getInventory();

        if (slot == -999) {
            // item drop action
        }

        if (slot < 0) {
            return;
        }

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
            else if (clicked.itemId == carried.itemId && clicked.components == carried.components) {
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
            else if (clicked.itemId == carried.itemId && clicked.components == carried.components) {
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
        Player* player = session->getPlayer();
        auto& state = player->getQuickCraftState();

        int header = button & 0x3;
        int type = (button >> 2) & 0x3;

        if (header == 0) {
            state.active = true;
            state.type = type;
            state.slots.clear();
            return;
        }
        else if (header == 1) {
            if (!state.active || slot < 0) {
                return;
            }

            state.slots.push_back(slot);

            return;
        }
        else if (header == 2) {
            if (!state.active) {
                return;
            }

            ItemStack& carried = player->getInventory().getCarriedItem();
            auto& inventory = player->getInventory();

            if (carried.isEmpty()) {
                state.active = false;
                state.slots.clear();

                //sync player inventory player->syncClientInventory();

                return;
            }

            if (state.type == 0) {
                static const auto& itemRegistry = ServiceContainer::getItemRegistry();

                std::vector<int16_t> validSlots;

                for (int16_t slotId : state.slots) {
                    if (std::find(validSlots.begin(), validSlots.end(), slotId) != validSlots.end()) {
                        continue;
                    }
                    
                    ItemStack& slot = player->getMenuSlot(slotId);

                    if (slot.isEmpty() ||
                        (slot.itemId == carried.itemId && slot.components == carried.components)) {
                        validSlots.push_back(slotId);
                    }
                }

                if (validSlots.size() > static_cast<size_t>(carried.count)) {
                    validSlots.resize(carried.count);
                }

                int32_t tempCarried = 0;
                int32_t stackCount = validSlots.size();

                if (stackCount <= 0) {
                    state.active = false;
                    state.slots.clear();
                    return;
                }

                tempCarried += carried.count % stackCount;
                int32_t eachStackAddValue = carried.count / stackCount;

                for (auto slotId : validSlots) {
                    ItemStack& slot = player->getMenuSlot(slotId);

                    if (slot.isEmpty()) {
                        slot = carried;
                        slot.count = 0;
                    }

                    slot.count += eachStackAddValue;

                    if (!slot.isEmpty()) {
                        int32_t maxStackSize = itemRegistry.getItem(slot.itemId)->maxStackSize;

                        if (slot.count > maxStackSize) {
                            tempCarried += slot.count - maxStackSize;
                            slot.count = maxStackSize;
                        }
                    }
                }

                carried.count = tempCarried;
            }
            else if (state.type == 1) {
                //static const auto& itemRegistry = ServiceContainer::getItemRegistry();

                //for (int16_t slot : state.slots) {
                //    ItemStack& target = player->getMenuSlot(slot);

                //    if (target.count < itemRegistry.getItem(target.itemId)->maxStackSize) {
                //        target.count += 1;
                //        carried.count -= 1;

                //        if (carried.count <= 0) {
                //            carried = ItemStack{};
                //        }
                //    }
                //}
            }

            state.active = false;
            state.slots.clear();
            return;
        }

        state.active = false;
        state.slots.clear();
	}

	void handlePickupAll(std::shared_ptr<Session> session, int16_t slot, int8_t button) {
        Player* player = session->getPlayer();

        if (!player) {
            return;
        }

        ItemStack& carried = player->getInventory().getCarriedItem();
        if (carried.isEmpty()) {
            return;
        }

        auto itemInfo = ServiceContainer::getItemRegistry().getItem(carried.itemId);
        if (!itemInfo) {
            return;
        }

        int32_t maxStackSize = itemInfo->maxStackSize;
        if (maxStackSize <= 0) {
            maxStackSize = 64;
        }

        for (int pass = 0; pass < 2; ++pass) {
            for (int32_t slotId = 0; slotId < player->getMenuSlotCount(); ++slotId) {
                ItemStack& slot = player->getMenuSlot(slotId);

                if (slot.isEmpty()) {
                    continue;
                }

                if (slot.itemId != carried.itemId || slot.components != carried.components) {
                    continue;
                }

                if (pass == 0 && slot.count >= maxStackSize) {
                    continue;
                }

                int32_t remaining = maxStackSize - carried.count;
                if (remaining <= 0) {
                    return;
                }

                int32_t moveCount = std::min(slot.count, maxStackSize - carried.count);

                carried.count += moveCount;
                slot.count -= moveCount;

                if (slot.count <= 0) {
                    slot = ItemStack{};
                }

                if (carried.count >= maxStackSize) {
                    return;
                }
            }
        }
	}
}