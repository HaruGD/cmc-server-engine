#include "Entity.hpp"
#include "Service/ServiceContainer.hpp"

Entity::Entity(int32_t entityId, const std::string& uuid) : m_entityId(entityId), m_uuid(uuid) {
	onSummon();
}

Entity::~Entity() {
	onDestroy(); // Caution required
	ServiceContainer::getEntityIdGenerator().release(m_entityId);
}

int32_t Entity::getEntityId() const {
	return m_entityId;
}

const std::string& Entity::getUuid() const {
	return m_uuid;
}

const PositionComponent& Entity::getPos() const {
	return m_pos;
}

const GameplayComponent& Entity::getGameplay() const {
	return m_gameplay;
}

StatsComponent& Entity::getStats() {
	return m_stats;
}

bool Entity::isDead() const {
	return m_isDead;
}

void Entity::setDead(bool dead) {
	m_isDead = dead;
}

void Entity::setWorld(World* world) {
	m_world = world;
}

World* Entity::getWorld() {
	return m_world;
}

void Entity::setPosition(double x, double y, double z) {
	m_pos.x = x;
	m_pos.y = y;
	m_pos.z = z;

	m_pos.chunkX = (int)x >> 4;
	m_pos.chunkZ = (int)z >> 4;
}

void Entity::setRotation(double yaw, double pitch) {
	m_pos.yaw = yaw;
	m_pos.pitch = pitch;
}

void Entity::setOnGround(bool isOnGround) {
	m_pos.isOnGround = isOnGround;
}

void Entity::tick() {
	//std::cout << "test" << std::endl;
	onTick();
}