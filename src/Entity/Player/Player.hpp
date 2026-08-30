#pragma once

#include "Common.h"
#include "World/Chunk/ChunkManager/ChunkManager.hpp"
#include "Entity/Entity.hpp"
#include "Entity/Player/Inventory/Inventory.hpp"
#include "PlayerData.hpp"
#include "Entity/Components.hpp"
#include "GUI/OpenMenu.hpp"
#include <unordered_set>

class Session;

class Player : public Entity {
private:
	std::string m_name;

	InventoryComponent m_inventory;
	OpenMenu m_openMenu;

	PlayerAbilitiesComponent m_playerAbilities;

	BlockBreakState m_blockBreakState;

	QuickCraftState m_quickCraftState;

	int32_t m_viewDistance = 12;
	std::unordered_set<int64_t> m_loadedChunks;

	Session* m_session = nullptr;

public:
	Player(uint32_t entityId, const std::string& uuid, const std::string& name, Session* session);

	void init() override {}

	void updateCooldown();

	void recordDeathLocation(const std::string& world, double x, double y, double z);

	bool tryUsePortal();

	const std::string& getName() const;
	InventoryComponent& getInventory();
	int32_t getViewDistance() const;

	void setGameMode(uint8_t gameMode);

	void onTick() override;

	[[nodiscard]]
	PlayerData createPlayerData() const;

	void loadPlayerData(const PlayerData& playerData);

	PlayerAbilitiesComponent& getAbilitiesComponent();

	Session* getSession() {
		return m_session;
	}

	void setViewDistance(int8_t viewDistance) {
		m_viewDistance = viewDistance;
	}

	BlockBreakState& getBlockBreakState() {
		return m_blockBreakState;
	}

	void syncInventorySlot(int32_t slot);

	std::array<ItemStack, 46> buildInventoryMenuSlots() const;

	ItemStack& getMenuSlot(int32_t menuSlot);

	QuickCraftState& getQuickCraftState() {
		return m_quickCraftState;
	}

	int32_t getMenuSlotCount() const;
};