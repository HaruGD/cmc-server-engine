#pragma once

#include "Common.h"
#include "Types.hpp"
#include "Entity/Entity.hpp"
#include "Service/ServiceContainer.hpp"
#include "Entity/EntityManager/EntitySpawnContext.hpp"

class World;

class EntityManager {
public:
	void init(World* world);

	Entity* getEntity(int32_t entityId);

	template<typename T>
	T* getEntity(int32_t entityId) {
		auto it = m_entities.find(entityId);

		if (it == m_entities.end()) {
			return nullptr;
		}
		
		return dynamic_cast<T*>(it->second.get());
	}

	Entity* addEntity(std::unique_ptr<Entity> entity);

	template<typename T>
	T* spawnEntity(const EntitySpawnContext& context) {
		auto entity = std::make_unique<T>(m_idGenerator.getEntityId(), m_uuidManager.getRandomUUID());

		entity->initTypeName(T::typeName);
		entity->init();

		entity->setPosition(context.position);
		entity->setRotation(context.angle);
		entity->setMotion(context.motion);

		T* ptr = entity.get();
		addEntity(std::move(entity));

		return ptr;
	}

	bool removeEntity(int32_t entityId);

private:
	std::unordered_map<int32_t, std::unique_ptr<Entity>> m_entities;
	std::unordered_map<uint64_t, std::vector<Entity*>> m_entityChunkMap;

	EntityIdGenerator& m_idGenerator = ServiceContainer::getEntityIdGenerator();
	UUIDManager& m_uuidManager = ServiceContainer::getUUIDManager();

	World* m_world = nullptr;
};