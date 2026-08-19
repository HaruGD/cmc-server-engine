#pragma once

#include "Common.h"
#include "Components.hpp"

class World;

class Entity {
protected:
	int32_t m_entityId;
	std::string m_uuid;

	PositionComponent m_pos;
	GameplayComponent m_gameplay;
	StatsComponent m_stats;

	bool m_isDead = false;

	World* m_world = nullptr;

public:
	Entity(int32_t entityId, const std::string& uuid);
	~Entity();

	virtual void onSummon() {}
	virtual void onDestroy() {}

	void tick();
	virtual void onTick() {}

	int32_t getEntityId() const;
	const std::string& getUuid() const;

	const PositionComponent& getPos() const;
	const GameplayComponent& getGameplay() const;
	StatsComponent& getStats();

	bool isDead() const;
	void setDead(bool dead);

	void setWorld(World* world);

	void setPosition(double x, double y, double z);
	void setRotation(double yaw, double pitch);
	void setOnGround(bool isOnGround);

	virtual void onSetPosition() {}
	virtual void onSetRotation() {}
	virtual void onSetOnGround() {}

	World* getWorld();
};