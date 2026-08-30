#include "Entity.hpp"
#include "Service/ServiceContainer.hpp"

Entity::Entity(int32_t entityId, const std::string& uuid) : m_entityId(entityId), m_uuid(uuid) {
	onSummon();
}

Entity::~Entity() {
	ServiceContainer::getEntityIdGenerator().release(m_entityId);
}

void Entity::initTypeName(const std::string& typeName) {
	m_typeName = typeName;

	auto* info = ServiceContainer::getEntityTypeRegistry().getEntityType(m_typeName);

	if (info) {
		m_protocolId = info->protocolId;
	}
}

const std::string& Entity::getTypeName() const {
	return m_typeName;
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

	onSetPosition();
}

void Entity::setPosition(Vec3 pos) {
	m_pos.x = pos.x;
	m_pos.y = pos.y;
	m_pos.z = pos.z;

	m_pos.chunkX = (int)pos.x >> 4;
	m_pos.chunkZ = (int)pos.z >> 4;

	onSetPosition();
}

void Entity::setRotation(double yaw, double pitch) {
	m_pos.yaw = yaw;
	m_pos.pitch = pitch;

	onSetRotation();
}

void Entity::setRotation(Angle angle) {
	m_pos.yaw = angle.yaw;
	m_pos.pitch = angle.pitch;

	onSetRotation();
}

void Entity::setOnGround(bool isOnGround) {
	m_pos.isOnGround = isOnGround;

	onSetOnGround();
}

void Entity::setMotion(double x, double y, double z) {
	m_pos.motionX = x;
	m_pos.motionY = y;
	m_pos.motionZ = z;

	onSetMotion();
}

void Entity::setMotion(Vec3 motion) {
	m_pos.motionX = motion.x;
	m_pos.motionY = motion.y;
	m_pos.motionZ = motion.z;

	onSetMotion();
}

void Entity::tick() {
	m_componentContainer.tick();

	onTick();
}