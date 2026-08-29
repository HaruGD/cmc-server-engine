#include "World.hpp"
#include "Network/Session/Session.hpp"

World::World(const std::string& worldName) : m_worldName(worldName), m_chunkManager() {
    m_entityManager.init(this);
    m_chunkManager.start();
    m_chunkViewManager.start();
}

std::optional<uint16_t> World::getBlock(int32_t x, int32_t y, int32_t z) {
    static const uint16_t air =
        ServiceContainer::getBlockRegistry()
        .getBlockId("minecraft:air");

    int32_t chunkX = x >> 4;
    int32_t chunkZ = z >> 4;

    int32_t localX = x & 15;
    int32_t localZ = z & 15;

    auto* chunk = m_chunkManager.getChunk(chunkX, chunkZ);

    if (!chunk) {
        return std::nullopt;
    }

    return chunk->getBlock(localX, y, localZ);
}

void World::setBlock(int32_t x, int32_t y, int32_t z, uint16_t blockId) {
    int32_t chunkX = x >> 4;
    int32_t chunkZ = z >> 4;

    int32_t localX = x & 15;
    int32_t localZ = z & 15;

    if (!m_chunkManager.setBlock(
        chunkX,
        chunkZ,
        localX,
        y,
        localZ,
        blockId))
    {
        m_chunkManager.requestChunkLoad(chunkX, chunkZ);

        // connect pending operation later
    }
}

Player* World::addPlayer(
	uint32_t entityId,
	const std::string& uuid,
	const std::string& name,
	std::shared_ptr<Session> session
) {
    if (m_players.contains(entityId)) {
        return nullptr;
    }

    auto player = std::make_unique<Player>(entityId, uuid, name, session.get());

    auto* ptr = player.get();

    player->setWorld(this);

    m_players.emplace(entityId, std::move(player));
    
    return ptr;
}

bool World::removePlayer(uint32_t entityId) {
    Player* player = getPlayer(entityId);

    if (!player) {
        return false;
    }

    m_chunkManager.removePlayer(player);
    m_chunkViewManager.removePlayer(player);

    return m_players.erase(entityId) != 0;
}

Player* World::getPlayer(uint32_t entityId) {
    auto it = m_players.find(entityId);

    if (it == m_players.end()) {
        return nullptr;
    }

    return it->second.get();
}

void World::tick() {
    m_chunkManager.tick();

    for (auto& [id, player] : m_players) {
        player->tick();
    }

    for (auto& [id, player] : m_players) {
        m_chunkViewManager.updatePlayerView(player.get());
    }

    m_chunkViewManager.tick();

    m_gameTime += 1;
}

std::vector<Player*> World::getPlayers() {
    std::vector<Player*> players;

    for (auto& [id, player] : m_players) {
        players.push_back(player.get());
    }

    return players;
}

Player* World::getPlayer(const std::string name) {
    for (auto& [id, player] : m_players) {
        //std::cout << "World getPlayer called (in for loop): " << player->getName() << "LLL" << std::endl;
        //std::cout << "Input Name: " << name << "LLL" << std::endl;
        if (player->getName() == name) {
            //std::cout << "World getPlayer called (in for loop) if continue" << std::endl;
            //std::cout << "World getPlayer: " << player << std::endl;
            return player.get();
        }
    }

    return nullptr;
}