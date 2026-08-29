#pragma once

#include "Common.h"
#include "Service/ServiceContainer.hpp"
#include <array>
#include <iostream>

struct QuickCraftState {
	bool active = false;
	int type = 0;
	std::vector<int16_t> slots;
};

class InventoryComponent {
public:
	static constexpr int32_t SLOT_COUNT = 46;

	ItemStack& getSlot(int32_t slot) {
		return m_slots[slot];
	}

	const ItemStack& getSlot(int32_t slot) const {
		return m_slots[slot];
	}

	void setSlot(int32_t slot, ItemStack stack) {
		m_slots[slot] = std::move(stack);
	}

	int32_t getSelectedHotbarSlot() const {
		return m_selectedHotbarSlot;
	}

	void setSelectedHotbarSlot(int32_t slot) {
		if (slot < 0 || slot >= 9) return;
		m_selectedHotbarSlot = slot;
	}

	ItemStack& getMainHandItem() {
		return m_slots[36 + m_selectedHotbarSlot];
	}

	const ItemStack& getMainHandItem() const {
		return m_slots[36 + m_selectedHotbarSlot];
	}

	ItemStack& getOffHandItem() {
		return m_slots[45];
	}

	const ItemStack& getOffHandItem() const {
		return m_slots[45];
	}

	std::array<ItemStack, SLOT_COUNT> getSlots() {
		return m_slots;
	}

	const std::array<ItemStack, SLOT_COUNT> getSlots() const {
		return m_slots;
	}

	void setSlots(std::array<ItemStack, SLOT_COUNT> slots) {
		m_slots = slots;
	}

	std::vector<ItemStack> getItems() {
		return std::vector<ItemStack>(m_slots.begin(), m_slots.end());
	}

	ItemStack& getCarriedItem() {
		return m_carriedItem;
	}

	void setCarriedItem(ItemStack stack) {
		m_carriedItem = stack;
	}

private:
	std::array<ItemStack, SLOT_COUNT> m_slots{};
	uint8_t m_selectedHotbarSlot = 0;

	ItemStack m_carriedItem;
};

//class InventoryComponent {
//private:
//	std::array<ItemStack, 41> m_slots{};
//	uint8_t m_selectedHotbarSlot = 0;
//
//public:
//	InventoryComponent() = default;
//	~InventoryComponent() = default;
//
//	[[nodiscard]]
//	uint8_t getSelectedHotbarSlot() const noexcept {
//		return m_selectedHotbarSlot;
//	}
//
//	[[nodiscard]]
//	const std::array<ItemStack, 41>& getSlots() const noexcept {
//		return m_slots;
//	}
//
//	[[nodiscard]]
//	std::array<ItemStack, 41>& getSlots() noexcept {
//		return m_slots;
//	}
//
//	void setSlots(const std::array<ItemStack, 41>& slots) {
//		m_slots = slots;
//	}
//
//	void setSelectedHotbarSlot(uint8_t slot) {
//		m_selectedHotbarSlot = slot;
//	}
//
//	void moveItem(uint8_t fromSlot, uint8_t toSlot) {
//		if (fromSlot >= 41 || toSlot >= 41) return;
//		if (fromSlot == toSlot) return;
//
//		m_slots[toSlot] = std::move(m_slots[fromSlot]);
//		//m_slots[fromSlot].clear();
//	}
//
//	void mergeItems(uint8_t fromSlot, uint8_t toSlot) {
//		if (fromSlot >= 41 || toSlot >= 41) return;
//
//		ItemStack& from = m_slots[fromSlot];
//		ItemStack& to = m_slots[toSlot];
//
//		//if (from.isEmpty()) return;
//
//		//if (to.isEmpty()) {
//		//	moveItem(fromSlot, toSlot);
//		//	return;
//		//}
//
//		const ItemRegistry& itemRegistry = ServiceContainer::getItemRegistry();
//
//		//const ItemInfo& itemInfo = itemRegistry.getItemInfo(from.itemId);
//
//		//if (from.itemId == to.itemId && itemInfo.maxStackSize > 1) {
//		//	uint8_t roomLeft = itemInfo.maxStackSize - to.count;
//
//		//	if (roomLeft > 0) {
//		//		uint8_t countToMove = std::min(from.count, roomLeft);
//
//		//		to.count += countToMove;
//		//		from.count -= countToMove;
//
//		//		if (from.count == 0) {
//		//			from.clear();
//		//		}
//		//	}
//		//}
//	}
//
//	inline const ItemStack& getSlot(uint8_t slotIdx) const {
//		return m_slots[slotIdx];
//	}
//
//	inline void setHotbarSlot(uint8_t slot) {
//		if (slot < 9) m_selectedHotbarSlot = slot;
//	}
//
//	inline ItemStack& getHeldItem() {
//		uint32_t actualSlotIdx = 36 + m_selectedHotbarSlot;
//		return m_slots[actualSlotIdx];
//	}
//
//	inline const ItemStack& getHeldItem() const {
//		uint32_t actualSlotIdx = 36 + m_selectedHotbarSlot;
//		return m_slots[actualSlotIdx];
//	}
//};