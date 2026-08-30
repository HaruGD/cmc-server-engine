#pragma once

#include "Common.h"
#include "Components.hpp"
#include "Types.hpp"
#include "Entity/Component/ComponentContainer.hpp"

class World;

class Entity {
protected:
	int32_t m_entityId;
	std::string m_uuid;

	std::string m_typeName;

	PositionComponent m_pos;
	GameplayComponent m_gameplay;
	StatsComponent m_stats;

	bool m_isDead = false;

	World* m_world = nullptr;

	int32_t m_protocolId = -1;

	ComponentContainer m_componentContainer;

public:
	Entity(int32_t entityId, const std::string& uuid);
	virtual ~Entity();

	virtual void onSummon() {}

	virtual void init() = 0;
	void initTypeName(const std::string& typeName);

	const std::string& getTypeName() const;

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
	World* getWorld();

	void setPosition(double x, double y, double z);
	void setPosition(Vec3 pos);
	void setRotation(double yaw, double pitch);
	void setRotation(Angle angle);
	void setMotion(double x, double y, double z);
	void setMotion(Vec3 motion);
	void setOnGround(bool isOnGround);

	virtual void onSetPosition() {}
	virtual void onSetRotation() {}
	virtual void onSetMotion() {}
	virtual void onSetOnGround() {}
};