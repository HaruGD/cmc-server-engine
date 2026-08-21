#pragma once

#include "Common.h"
#include "World/World.hpp"
#include "Entity/Player/DataSaver/PlayerDataSaveAndLoader.hpp"

class WorldManager {
public:
	WorldManager() = default;
	~WorldManager() = default;

	WorldManager(const WorldManager&) = delete;
	WorldManager& operator=(const WorldManager&) = delete;

	WorldManager(WorldManager&&) = delete;
	WorldManager& operator=(WorldManager&&) = delete;

	World* createWorld(const std::string& worldName);
	bool addWorld(std::unique_ptr<World> world);
	World* getWorld(const std::string& worldName);
	bool hasWorld(const std::string& worldName);
	bool removeWorld(const std::string& worldName);

	Player* addPlayer(
		const std::string& worldName,
		uint32_t entityId,
		const std::string& uuid,
		const std::string& name,
		std::shared_ptr<Session> session
	);
	bool removePlayer(uint32_t entityId);
	Player* getPlayer(uint32_t entityId);
	Player* getPlayer(const std::string name);
	void savePlayer(Player* player);

	void tick();
	void clear();

	World* getDefaultWorld();
	bool setDefaultWorld(const std::string& worldName);

	std::size_t getTotalPlayerCount() const noexcept;

	std::vector<World*> getWorlds();

private:
	std::unordered_map<std::string, std::unique_ptr<World>> m_worlds;
	std::string m_defaultWorldName;
};