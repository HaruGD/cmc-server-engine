#include "ChunkManager.hpp"
#include "World/Chunk/ChunkSerializer/ChunkSerializer.hpp"
#include "Entity/Player/Player.hpp"
#include "Service/ServiceContainer.hpp"

void ChunkManager::start() {
    m_loadWorker.start();
}

void ChunkManager::shutdown() {
    m_loadWorker.shutdown();
}

void ChunkManager::requestChunkLoad(int32_t x, int32_t z) {
    uint64_t key = makeKey(x, z);

    if (m_chunks.contains(key)) {
        return;
    }

    if (m_loadingChunks.contains(key)) {
        return;
    }

    m_loadingChunks.insert(key);

    m_loadWorker.requestLoad(x, z);
}

void ChunkManager::processLoadResults() {
    ChunkLoadResult result;

    while (m_loadWorker.tryGetResult(result)) {
        uint64_t key = makeKey(result.x, result.z);

        m_loadingChunks.erase(key);

        ChunkRuntimeInfo info;
        info.chunk = std::move(result.chunk);

        m_chunks.emplace(key, std::move(info));

        // Pending operation process
    }
}

// ----------- Chunk Manager -------------

uint64_t ChunkManager::makeKey(int32_t x, int32_t z) {
    return
        (static_cast<uint64_t>(
            static_cast<uint32_t>(x)
            ) << 32) |
        static_cast<uint32_t>(z);
}

Chunk* ChunkManager::getChunk(int32_t x, int32_t z) {
    auto it = m_chunks.find(makeKey(x, z));

    if (it == m_chunks.end()) {
        return nullptr;
    }

    return it->second.chunk.get();
}

Chunk& ChunkManager::loadChunk(int32_t x, int32_t z) {
    uint64_t key = makeKey(x, z);

    auto it = m_chunks.find(key);

    if (it != m_chunks.end()) {
        return *it->second.chunk;
    }

    ChunkRuntimeInfo info;

    info.chunk = std::make_unique<Chunk>(x, z, -64);

    m_chunkGenerator.generate(*info.chunk);

    Chunk& result = *info.chunk;
    m_chunks.emplace(key, std::move(info));

    return result;
}

bool ChunkManager::isChunkLoaded(int32_t x, int32_t z) const {
    return m_chunks.contains(makeKey(x, z));
}

void ChunkManager::unloadChunk(int32_t x, int32_t z) {
    auto it = m_chunks.find(makeKey(x, z));

    if (it == m_chunks.end()) {
        return;
    }

    //saveChunk(*it->second.chunk);
    m_chunks.erase(makeKey(x, z));
}

void ChunkManager::updatePlayerLoadArea(Player* player) {
    if (!player) {
        return;
    }

    auto config = ServiceContainer::getServerConfig();
    auto viewDistance = player->getViewDistance();

    if (viewDistance > config.maxViewDistance) {
        viewDistance = config.maxViewDistance;
    }

    if (config.simulationDistance > viewDistance) {
        viewDistance = config.simulationDistance;
    }

    auto playerIt = m_playerLoadStates.find(player->getEntityId());

    if (playerIt != m_playerLoadStates.end()) {
        auto oldChunkX = playerIt->second.chunkX;
        auto oldChunkZ = playerIt->second.chunkZ;
        auto oldLoadRadius = playerIt->second.loadRadius;

        for (int x = oldChunkX - oldLoadRadius; x <= oldChunkX + oldLoadRadius; ++x) {
            for (int z = oldChunkZ - oldLoadRadius; z <= oldChunkZ + oldLoadRadius; ++z) {
                auto it = m_chunks.find(makeKey(x, z));

                if (it == m_chunks.end()) {
                    continue;
                }

                assert(it->second.loadReferences > 0);
                it->second.loadReferences -= 1;

                if (it->second.loadReferences == 0) {
                    it->second.unloadScheduled = true;
                    it->second.unloadTime = std::chrono::steady_clock::now() + std::chrono::seconds(20);
                }
            }
        }
    }

    auto chunkX = player->getPos().chunkX;
    auto chunkZ = player->getPos().chunkZ;
    auto loadRadius = viewDistance + 1;

    for (int x = chunkX - loadRadius; x <= chunkX + loadRadius; ++x) {
        for (int z = chunkZ - loadRadius; z <= chunkZ + loadRadius; ++z) {
            auto it = m_chunks.find(makeKey(x, z));

            if (it == m_chunks.end()) {
                loadChunk(x, z);
                it = m_chunks.find(makeKey(x, z));
            }

            it->second.loadReferences += 1;

            if (it->second.loadReferences > 0) {
                it->second.unloadScheduled = false;
            }
        }
    }

    m_playerLoadStates.insert_or_assign(
        player->getEntityId(),
        PlayerLoadState{
            chunkX,
            chunkZ,
            loadRadius
        }
    );
}

void ChunkManager::removePlayer(Player* player) {
    auto playerIt = m_playerLoadStates.find(player->getEntityId());

    if (playerIt != m_playerLoadStates.end()) {
        auto oldChunkX = playerIt->second.chunkX;
        auto oldChunkZ = playerIt->second.chunkZ;
        auto oldLoadRadius = playerIt->second.loadRadius;

        for (int x = oldChunkX - oldLoadRadius; x <= oldChunkX + oldLoadRadius; ++x) {
            for (int z = oldChunkZ - oldLoadRadius; z <= oldChunkZ + oldLoadRadius; ++z) {
                auto it = m_chunks.find(makeKey(x, z));

                if (it == m_chunks.end()) {
                    continue;
                }

                assert(it->second.loadReferences > 0);
                it->second.loadReferences -= 1;

                if (it->second.loadReferences == 0) {
                    it->second.unloadScheduled = true;
                    it->second.unloadTime = std::chrono::steady_clock::now() + std::chrono::seconds(20);
                }
            }
        }
    }
}

void ChunkManager::tick() {
    auto now = std::chrono::steady_clock::now();

    std::vector<std::pair<int32_t, int32_t>> unloadList;

    for (auto& [key, info] : m_chunks) {
        if (info.loadReferences == 0 && info.unloadScheduled && now >= info.unloadTime) {
            unloadList.emplace_back(
                info.chunk->getX(),
                info.chunk->getZ()
            );
        }
    }

    for (auto [x, z] : unloadList) {
        unloadChunk(x, z);
    }

    processLoadResults();
}