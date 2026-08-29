#include "World/World.hpp"
#include "EntityManager.hpp"
#include "Utils.hpp"

void EntityManager::init(World* world) {
	m_world = world;
}

Entity* EntityManager::getEntity(int32_t entityId) {
	auto it = m_entities.find(entityId);

	if (it == m_entities.end()) {
		return nullptr;
	}

	return it->second.get();
}

Entity* EntityManager::addEntity(std::unique_ptr<Entity> entity) {
	int32_t id = entity->getEntityId();
	Entity* ptr = entity.get();

	entity->setWorld(m_world);

	m_entities.emplace(id, std::move(entity));

	int32_t chunkX = ptr->getPos().chunkX;
	int32_t chunkZ = ptr->getPos().chunkZ;

	uint64_t chunkKey = Utils::packInt32Pair(chunkX, chunkZ);

	m_entityChunkMap[chunkKey].push_back(ptr);

	return ptr;
}

bool EntityManager::removeEntity(int32_t entityId) {
	auto it = m_entities.find(entityId);

	if (it == m_entities.end()) {
		return false;
	}

	Entity* entity = it->second.get();

	int32_t chunkX = entity->getPos().chunkX;
	int32_t chunkZ = entity->getPos().chunkZ;
	uint64_t chunkKey = Utils::packInt32Pair(chunkX, chunkZ);

	auto chunkIt = m_entityChunkMap.find(chunkKey);

	if (chunkIt != m_entityChunkMap.end()) {
		std::erase(chunkIt->second, entity);

		if (chunkIt->second.empty()) {
			m_entityChunkMap.erase(chunkIt);
		}
	}

	m_entities.erase(it);
	return true;
}