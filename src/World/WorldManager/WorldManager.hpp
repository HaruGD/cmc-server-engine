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

//class WorldManager {
//public:
//	WorldManager() = default;
//	~WorldManager() = default;
//
//	WorldManager(const WorldManager&) = delete;
//	WorldManager& operator=(const WorldManager&) = delete;
//
//	WorldManager(WorldManager&&) = delete;
//	WorldManager& operator=(WorldManager&&) = delete;
//
//	/*
//		새 월드를 생성하고 등록한다.
//
//		같은 이름의 월드가 이미 존재하면
//		기존 월드 포인터를 반환한다.
//	*/
//	[[nodiscard]]
//	World* createWorld(const std::string& worldName);
//
//	/*
//		외부에서 생성된 월드를 등록한다.
//
//		등록 성공 시 true,
//		널 포인터이거나 같은 이름이 존재하면 false.
//	*/
//	bool addWorld(std::unique_ptr<World> world);
//
//	/*
//		이름으로 월드를 찾는다.
//	*/
//	[[nodiscard]]
//	World* getWorld(
//		const std::string& worldName
//	) noexcept;
//
//	[[nodiscard]]
//	const World* getWorld(
//		const std::string& worldName
//	) const noexcept;
//
//	/*
//		월드가 존재하는지 확인한다.
//	*/
//	[[nodiscard]]
//	bool hasWorld(
//		const std::string& worldName
//	) const noexcept;
//
//	/*
//		월드를 제거한다.
//
//		월드 안에 플레이어나 저장되지 않은 데이터가
//		있는지는 호출자가 먼저 처리해야 한다.
//	*/
//	bool removeWorld(
//		const std::string& worldName
//	);
//
//	/*
//		기본 월드를 지정한다.
//		존재하지 않는 월드 이름은 지정할 수 없다.
//	*/
//	bool setDefaultWorld(
//		const std::string& worldName
//	);
//
//	[[nodiscard]]
//	World* getDefaultWorld() noexcept;
//
//	[[nodiscard]]
//	const World* getDefaultWorld() const noexcept;
//
//	[[nodiscard]]
//	const std::string& getDefaultWorldName() const noexcept;
//
//	/*
//		모든 월드를 한 틱씩 실행한다.
//	*/
//	void tick();
//
//	void clear();
//
//	[[nodiscard]]
//	std::size_t getWorldCount() const noexcept;
//
//	Player* addPlayer(const std::string& uuid, const std::string& playerName, std::shared_ptr<Session> session);
//
//	bool savePlayer(Player* player);
//
//	std::size_t getTotalPlayerCount() const noexcept;
//
//private:
//	std::unordered_map<
//		std::string,
//		std::unique_ptr<World>
//	> m_worlds;
//
//	std::string m_defaultWorldName;
//};