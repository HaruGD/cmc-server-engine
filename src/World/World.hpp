#pragma once

#include "Common.h"

#include "World/Chunk/Chunk.hpp"
#include "World/Chunk/ChunkGenerator/ChunkGenerator.hpp"
#include "World/Chunk/ChunkManager/ChunkManager.hpp"
#include "World/Chunk/ChunkViewManager/ChunkViewManager.hpp"

#include "Entity/Player/Player.hpp"
#include "Service/ServiceContainer.hpp"

class World {
public:
	World(const std::string& worldName);
	~World() = default;

	World(const World&) = delete;
	World& operator=(const World&) = delete;

	ChunkManager& getChunkManager() {
		return m_chunkManager;
	}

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

	std::string getWorldName() {
		return m_worldName;
	}

	std::string getName() {
		return m_worldName;
	}

	size_t getPlayerCount() {
		return m_players.size();
	}

	std::vector<Player*> getPlayers();

	ChunkViewManager& getChunkViewManager() {
		return m_chunkViewManager;
	}

	uint64_t getGameTime() {
		return m_gameTime;
	}

private:
	std::string m_worldName;
	ChunkManager m_chunkManager;
	ChunkViewManager m_chunkViewManager;
	std::unordered_map<uint32_t, std::unique_ptr<Player>> m_players;

	uint64_t m_gameTime = 0;
};

//class World {
//public:
//	World(const std::string& worldName);
//	~World() = default;
//
//	World(const World&) = delete;
//	World& operator=(const World&) = delete;
//
//	World(World&&) = delete;
//	World& operator=(World&&) = delete;
//
//	//[[nodiscard]]
//	//const std::string& getName() const noexcept {
//	//	return m_worldName;
//	//}
//
//	//bool addPlayer(
//	//	uint32_t entityId,
//	//	const std::string& uuid,
//	//	const std::string& name,
//	//	std::shared_ptr<Session> session
//	//);
//
//	//bool removePlayer(uint32_t entityId);
//
//	//[[nodiscard]] Player* getPlayer(
//	//	uint32_t entityId
//	//) noexcept;
//
//	//[[nodiscard]] const Player* getPlayer(
//	//	uint32_t entityId
//	//) const noexcept;
//
//	//void tick();
//
//	//bool tryPlaceBlock(
//	//	Player& player,
//	//	int32_t targetX,
//	//	int32_t targetY,
//	//	int32_t targetZ
//	//);
//
//	//bool tryRemoveBlock(
//	//	Player& player,
//	//	int32_t targetX,
//	//	int32_t targetY,
//	//	int32_t targetZ
//	//);
//
//	//[[nodiscard]] std::shared_ptr<Chunk> getChunk(
//	//	int32_t chunkX,
//	//	int32_t chunkZ
//	//) noexcept;
//
//	//[[nodiscard]] std::shared_ptr<const Chunk> getChunk(
//	//	int32_t chunkX,
//	//	int32_t chunkZ
//	//) const noexcept;
//
//	//[[nodiscard]] uint64_t getGameTick() const noexcept;
//
//	//[[nodiscard]] std::size_t getPlayerCount() const noexcept;
//
//	//[[nodiscard]] std::size_t getLoadedChunkCount() const noexcept;
//
//private:
//	//struct PlayerChunkState {
//	//	int32_t centerChunkX = 0;
//	//	int32_t centerChunkZ = 0;
//	//	int32_t viewDistance = 0;
//
//	//	bool initialized = false;
//
//	//	std::unordered_set<int64_t> visibleChunks;
//	//};
//
//private:
////	void tickPlayers();
////
////	void updatePlayerChunks();
////
////	void updatePlayerChunkState(
////		Player& player,
////		PlayerChunkState& state
////	);
////
////	void releasePlayerChunks(
////		PlayerChunkState& state
////	);
////
////	[[nodiscard]] std::unordered_set<int64_t>
////		buildVisibleChunkSet(
////			int32_t centerChunkX,
////			int32_t centerChunkZ,
////			int32_t viewDistance
////		) const;
////
////	[[nodiscard]] std::shared_ptr<Chunk>
////		getOrCreateChunk(
////			int32_t chunkX,
////			int32_t chunkZ
////		);
////
////private:
////	uint64_t m_gameTick = 0;
////	std::string m_worldName;
////
////	ChunkGenerator m_generator;
////	WorldChunkManager m_chunkManager;
////
////	std::unordered_map<
////		uint32_t,
////		std::unique_ptr<Player>
////	> m_players;
////
////	std::unordered_map<
////		uint32_t,
////		PlayerChunkState
////	> m_playerChunkStates;
//};