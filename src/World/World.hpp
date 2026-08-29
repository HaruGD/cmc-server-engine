#pragma once

#include "Common.h"

#include "World/Chunk/Chunk.hpp"
#include "World/Chunk/ChunkGenerator/ChunkGenerator.hpp"
#include "World/Chunk/ChunkManager/ChunkManager.hpp"
#include "World/Chunk/ChunkViewManager/ChunkViewManager.hpp"

#include "Entity/Player/Player.hpp"
#include "Entity/EntityManager/EntityManager.hpp"

#include "Service/ServiceContainer.hpp"

class World {
public:
	World(const std::string& worldName);
	~World() = default;

	World(const World&) = delete;
	World& operator=(const World&) = delete;

	std::optional<uint16_t> getBlock(int32_t x, int32_t y, int32_t z);
	void setBlock(int32_t x, int32_t y, int32_t z, uint16_t blockId);

	Player* addPlayer(
		uint32_t entityId,
		const std::string& uuid,
		const std::string& name,
		std::shared_ptr<Session> session
	);
	bool removePlayer(uint32_t entityId);

	Player* getPlayer(uint32_t entityId);
	Player* getPlayer(const std::string name);

	void tick();

	const std::string& getName() {
		return m_worldName;
	}

	size_t getPlayerCount() {
		return m_players.size();
	}

	std::vector<Player*> getPlayers();

	uint64_t getGameTime() {
		return m_gameTime;
	}

	// --------------------------------- Get Manager ---------------------------------

	ChunkManager& getChunkManager() {
		return m_chunkManager;
	}

	const ChunkManager& getChunkManager() const {
		return m_chunkManager;
	}

	ChunkViewManager& getChunkViewManager() {
		return m_chunkViewManager;
	}

	const ChunkViewManager& getChunkViewManager() const {
		return m_chunkViewManager;
	}

	EntityManager& getEntityManager() {
		return m_entityManager;
	}

	const EntityManager& getEntityManager() const {
		return m_entityManager;
	}

private:
	std::string m_worldName;
	ChunkManager m_chunkManager;
	ChunkViewManager m_chunkViewManager;

	EntityManager m_entityManager;

	std::unordered_map<uint32_t, std::unique_ptr<Player>> m_players;

	uint64_t m_gameTime = 0;
};

