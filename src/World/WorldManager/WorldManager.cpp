#include "WorldManager.hpp"
#include "Entity/Player/DataSaver/PlayerDataSaveAndLoader.hpp"
#include <iostream>

World* WorldManager::createWorld(const std::string& worldName) {
	auto it = m_worlds.find(worldName);
	
	if (it != m_worlds.end()) {
		return nullptr;
	}

	auto world = std::make_unique<World>(worldName);
	auto ptr = world.get();

	m_worlds.emplace(worldName, std::move(world));

	return ptr;
}

bool WorldManager::addWorld(std::unique_ptr<World> world) {
	if (!world) {
		return false;
	}

	const auto& worldName = world->getWorldName();

	if (m_worlds.find(worldName) != m_worlds.end()) {
		return false;
	}

	m_worlds.emplace(worldName, std::move(world));

	return true;
}

World* WorldManager::getWorld(const std::string& worldName) {
	auto it = m_worlds.find(worldName);

	if (it == m_worlds.end()) {
		return nullptr;
	}

	return it->second.get();
}

bool WorldManager::hasWorld(const std::string& worldName) {
	return m_worlds.contains(worldName);
}

bool WorldManager::removeWorld(const std::string& worldName) {
	if (m_worlds.erase(worldName) == 0) {
		return false;
	}

	if (m_defaultWorldName == worldName) {
		m_defaultWorldName.clear();
	}

	return true;
}

Player* WorldManager::addPlayer(
	const std::string& worldName,
	uint32_t entityId,
	const std::string& uuid,
	const std::string& name,
	std::shared_ptr<Session> session
) {
	auto* world = getWorld(worldName);

	if (!world) {
		return nullptr;
	}

	return world->addPlayer(
		entityId,
		uuid,
		name,
		session
	);
}

bool WorldManager::removePlayer(uint32_t entityId) {
	for (auto& [name, world] : m_worlds) {
		if (world->removePlayer(entityId)) {
			return true;
		}
	}

	return false;
}

Player* WorldManager::getPlayer(uint32_t entityId) {
	for (auto& [name, world] : m_worlds) {
		auto* player = world->getPlayer(entityId);

		if (player) {
			return player;
		}
	}

	return nullptr;
}

void WorldManager::tick() {
	for (auto& [name, world] : m_worlds) {
		world->tick();
	}
}

World* WorldManager::getDefaultWorld() {
	if (m_defaultWorldName.empty()) {
		return nullptr;
	}

	return getWorld(m_defaultWorldName);
}

bool WorldManager::setDefaultWorld(const std::string& worldName) {
	if (!hasWorld(worldName)) {
		return false;
	}

	m_defaultWorldName = worldName;

	return true;
}

void WorldManager::clear() {
	m_worlds.clear();
	m_defaultWorldName.clear();
}

std::size_t WorldManager::getTotalPlayerCount() const noexcept {
	size_t total = 0;

	for (auto& [name, world] : m_worlds) {
		total += world->getPlayerCount();
	}

	return total;
}

void WorldManager::savePlayer(Player* player) {
	if (!player) {
		return;
	}

	PlayerDataSaveAndLoader::savePlayerData(player->createPlayerData());
}

std::vector<World*> WorldManager::getWorlds() {
	std::vector<World*> worlds;

	for (auto& [name, world] : m_worlds) {
		worlds.push_back(world.get());
	}

	return worlds;
}

Player* WorldManager::getPlayer(const std::string name) {
	for (auto& [nameId, world] : m_worlds) {
		Player* player = world->getPlayer(name);
		if (player) {
			//std::cout << "WorldManager getPlayer: " << player << std::endl;
			return player;
		}
	}

	return nullptr;
}