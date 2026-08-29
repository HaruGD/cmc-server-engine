#include "Player.hpp"
#include "World/World.hpp"
#include "Network/Session/Session.hpp"
#include "Network/Protocol/Factory/PacketFactory.hpp"
#include "GUI/MenuSlot.hpp"

Player::Player(uint32_t entityId, const std::string& uuid, const std::string& name, Session* session)
	: Entity(entityId, uuid), m_name(name), m_session(session) {
	setGameMode(ServiceContainer::getServerConfig().defaultGameMode);
}

void Player::updateCooldown() {
	if (m_gameplay.portalCooldownTicks > 0) {
		m_gameplay.portalCooldownTicks--;
	}
}

void Player::recordDeathLocation(const std::string& world, double x, double y, double z) {
	m_gameplay.lastDeathWorld = world;
	m_gameplay.lastDeathX = x;
	m_gameplay.lastDeathY = y;
	m_gameplay.lastDeathZ = z;
	m_gameplay.hasDeathLocation = true;
}

bool Player::tryUsePortal() {
	if (m_gameplay.portalCooldownTicks > 0) return false;

	m_gameplay.portalCooldownTicks = 80;
	return true;
}

const std::string& Player::getName() const {
	return m_name;
}

InventoryComponent& Player::getInventory() {
	return m_inventory;
}

void Player::onTick() {
	updateCooldown();

	m_pos.motionX = m_pos.x - m_pos.lastX;
	m_pos.motionY = m_pos.y - m_pos.lastY;
	m_pos.motionZ = m_pos.z - m_pos.lastZ;

	m_pos.lastX = m_pos.x;
	m_pos.lastY = m_pos.y;
	m_pos.lastZ = m_pos.z;
}

int32_t Player::getViewDistance() const {
	return m_viewDistance;
}

void Player::setGameMode(uint8_t gameMode) {
	if (gameMode > 3) {
		return;
	}

	m_gameplay.previousGameMode = m_gameplay.gameMode;

	m_playerAbilities.invulnerable = false;
	m_playerAbilities.flying = false;
	m_playerAbilities.allowFlying = false;
	m_playerAbilities.instabuild = false;

	switch (gameMode) {
	case 0:
		m_gameplay.gameMode = gameMode;
		break;

	case 1:
		m_gameplay.gameMode = gameMode;
		m_playerAbilities.invulnerable = true;
		m_playerAbilities.allowFlying = true;
		m_playerAbilities.instabuild = true;
		break;

	case 2:
		m_gameplay.gameMode = gameMode;
		break;

	case 3:
		m_gameplay.gameMode = gameMode;
		m_playerAbilities.invulnerable = true;
		m_playerAbilities.flying = true;
		m_playerAbilities.allowFlying = true;
		break;

	default:
		break;
	}
}

PlayerAbilitiesComponent& Player::getAbilitiesComponent() {
	return m_playerAbilities;
}

PlayerData Player::createPlayerData() const {
	PlayerData playerData;

	playerData.uuid = m_uuid;

	if (m_world != nullptr) {
		playerData.worldName = m_world->getName();
	}

	playerData.x = m_pos.x;
	playerData.y = m_pos.y;
	playerData.z = m_pos.z;

	playerData.motionX = m_pos.motionX;
	playerData.motionY = m_pos.motionY;
	playerData.motionZ = m_pos.motionZ;

	playerData.lastX = m_pos.lastX;
	playerData.lastY = m_pos.lastY;
	playerData.lastZ = m_pos.lastZ;

	playerData.yaw = m_pos.yaw;
	playerData.pitch = m_pos.pitch;

	playerData.health = m_stats.health;

	playerData.foodLevel = m_stats.foodLevel;
	playerData.foodExhaustion = m_stats.foodExhaustion;
	playerData.foodSaturation = m_stats.foodSaturation;

	playerData.totalExperience = m_stats.totalExperience;

	playerData.selectedSlot = m_inventory.getSelectedHotbarSlot();

	playerData.inventory = m_inventory.getSlots();

	playerData.lastDeathWorld = m_gameplay.lastDeathWorld;
	playerData.lastDeathX = m_gameplay.lastDeathX;
	playerData.lastDeathY = m_gameplay.lastDeathY;
	playerData.lastDeathZ = m_gameplay.lastDeathZ;
	playerData.hasDeathLocation = m_gameplay.hasDeathLocation;

	playerData.portalCooldownTicks = m_gameplay.portalCooldownTicks;

	playerData.gameMode = m_gameplay.gameMode;
	playerData.previousGameMode = m_gameplay.previousGameMode;

	playerData.flying = m_playerAbilities.flying;

	return playerData;
}

void Player::loadPlayerData(const PlayerData& playerData) {
	m_pos.x = playerData.x;
	m_pos.y = playerData.y;
	m_pos.z = playerData.z;

	m_pos.motionX = playerData.motionX;
	m_pos.motionY = playerData.motionY;
	m_pos.motionZ = playerData.motionZ;

	m_pos.lastX = playerData.lastX;
	m_pos.lastY = playerData.lastY;
	m_pos.lastZ = playerData.lastZ;

	m_pos.yaw = playerData.yaw;
	m_pos.pitch = playerData.pitch;

	m_stats.health = playerData.health;

	m_stats.foodLevel =
		playerData.foodLevel;

	m_stats.foodExhaustion =
		playerData.foodExhaustion;

	m_stats.foodSaturation =
		playerData.foodSaturation;

	m_stats.totalExperience =
		playerData.totalExperience;

	m_inventory.setSlots(
		playerData.inventory
	);

	m_inventory.setSelectedHotbarSlot(
		playerData.selectedSlot
	);

	m_gameplay.lastDeathWorld =
		playerData.lastDeathWorld;

	m_gameplay.lastDeathX =
		playerData.lastDeathX;

	m_gameplay.lastDeathY =
		playerData.lastDeathY;

	m_gameplay.lastDeathZ =
		playerData.lastDeathZ;

	m_gameplay.hasDeathLocation =
		playerData.hasDeathLocation;

	m_gameplay.portalCooldownTicks =
		playerData.portalCooldownTicks;

	setGameMode(playerData.gameMode);

	m_gameplay.previousGameMode =
		playerData.previousGameMode;

	m_playerAbilities.flying = playerData.flying;
}

void Player::syncInventorySlot(int32_t slot) {
	const auto& item = m_inventory.getSlot(slot);

	//std::cout << "[SYNC SLOT] slot=" << slot
	//	<< " itemId=" << item.itemId
	//	<< " count=" << item.count << '\n';

	m_session->sendPacket(
		PlayerInventory::createSetPlayerInventory(
			slot,
			item
		)
	);
}

std::array<ItemStack, 46> Player::buildInventoryMenuSlots() const {
	std::array<ItemStack, 46> slots{};

	slots[0] = m_inventory.getSlot(41);
	slots[1] = m_inventory.getSlot(42);
	slots[2] = m_inventory.getSlot(43);
	slots[3] = m_inventory.getSlot(44);
	slots[4] = m_inventory.getSlot(45);

	for (int i = 9; i <= 35; ++i) {
		slots[i] = m_inventory.getSlot(i);
	}

	for (int i = 0; i <= 8; ++i) {
		slots[36 + i] = m_inventory.getSlot(i);
	}

	slots[8] = m_inventory.getSlot(36);
	slots[7] = m_inventory.getSlot(37);
	slots[6] = m_inventory.getSlot(38);
	slots[5] = m_inventory.getSlot(39);

	slots[45] = m_inventory.getSlot(40);

	return slots;
}

ItemStack& Player::getMenuSlot(int32_t menuSlot) {
	switch (m_openMenu.type) {
	case MenuType::Player: {
		int32_t inventorySlot = MenuSlot::menuToInventorySlot(MenuType::Player, menuSlot);
		if (inventorySlot < 0) throw std::out_of_range("Invalied player menu slot");

		return m_inventory.getSlot(inventorySlot);
	}

	case MenuType::Generic9x1:
	case MenuType::Generic9x2:
	case MenuType::Generic9x3:
	case MenuType::Generic9x4:
	case MenuType::Generic9x5:
	case MenuType::Generic9x6: {
		int32_t inventorySlot = MenuSlot::menuToInventorySlot(m_openMenu.type, menuSlot);

		if (inventorySlot >= 0) {
			return m_inventory.getSlot(inventorySlot);
		}

		if (!m_openMenu.container) {
			throw std::runtime_error("Menu container is null");
		}

		return m_openMenu.container->getSlot(menuSlot);
	}

	case MenuType::Furnace: {
		int32_t inventorySlot = MenuSlot::menuToInventorySlot(MenuType::Furnace, menuSlot);

		if (inventorySlot >= 0) {
			return m_inventory.getSlot(inventorySlot);
		}

		if (!m_openMenu.container) {
			throw std::runtime_error("Menu container is null");
		}

		return m_openMenu.container->getSlot(menuSlot);
	}
	}

	throw std::out_of_range("Invalid menu slot");
}

int32_t Player::getMenuSlotCount() const {
	switch (m_openMenu.type) {
	case MenuType::Player:
		return 46;

	case MenuType::Generic9x1:
		return 9 + 36;

	case MenuType::Generic9x2:
		return 18 + 36;

	case MenuType::Generic9x3:
		return 27 + 36;

	case MenuType::Generic9x4:
		return 36 + 36;

	case MenuType::Generic9x5:
		return 45 + 36;

	case MenuType::Generic9x6:
		return 54 + 36;

	case MenuType::Furnace:
		return 3 + 36;
	}

	return 0;
}