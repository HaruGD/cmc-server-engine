#include "ChunkManager.hpp"
#include "World/Chunk/ChunkSerializer/ChunkSerializer.hpp"
#include "Entity/Player/Player.hpp"
#include "Service/ServiceContainer.hpp"

void ChunkManager::start() {
    m_loadWorker.start();
    m_saveWorker.start();
}

void ChunkManager::shutdown() {
    m_loadWorker.shutdown();
    m_saveWorker.shutdown();
}

bool ChunkManager::setBlock(
    int32_t chunkX,
    int32_t chunkZ,
    int32_t localX,
    int32_t y,
    int32_t localZ,
    uint16_t blockId
) {
    auto it = m_chunks.find(makeKey(chunkX, chunkZ));

    if (it == m_chunks.end()) {
        return false;
    }

    it->second.chunk->setBlock(
        localX,
        y,
        localZ,
        blockId
    );

    ++it->second.revision;

    return true;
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

        int32_t references = 0;

        for (const auto& [entityId, state] : m_playerLoadStates) {
            if (result.x >= state.chunkX - state.loadRadius &&
                result.x <= state.chunkX + state.loadRadius &&
                result.z >= state.chunkZ - state.loadRadius &&
                result.z <= state.chunkZ + state.loadRadius) {
                ++references;
            }
        }

        ChunkRuntimeInfo info;
        info.chunk = std::move(result.chunk);
        info.loadReferences = references;

        if (references == 0) {
            info.unloadScheduled = true;
            info.unloadTime = std::chrono::steady_clock::now() + std::chrono::seconds(20);
        }

        m_chunks.emplace(key, std::move(info));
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
                requestChunkLoad(x, z);
                continue;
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

        m_playerLoadStates.erase(playerIt);
    }
}

void ChunkManager::processSaveResults() {
    ChunkSaveResult result;

    while (m_saveWorker.tryGetResult(result)) {
        auto it = m_chunks.find(makeKey(result.x, result.z));

        if (it == m_chunks.end()) {
            continue;
        }

        auto& info = it->second;

        info.saveInProgress = false;

        if (!result.success) {
            continue;
        }

        info.savedRevision = result.revision;
    }
}

void ChunkManager::tick() {
    processLoadResults();
    processSaveResults();

    auto now = std::chrono::steady_clock::now();

    std::vector<std::pair<int32_t, int32_t>> unloadList;

    for (auto& [key, info] : m_chunks) {
        if (info.loadReferences != 0 ||
            !info.unloadScheduled ||
            now < info.unloadTime) {
            continue;
        }

        if (info.saveInProgress) {
            continue;
        }

        if (info.revision != info.savedRevision) {
            auto snapshot =
                ChunkSnapshotGenerator::generate(*info.chunk);

            m_saveWorker.requestSave({
                .x = info.chunk->getX(),
                .z = info.chunk->getZ(),
                .revision = info.revision,
                .snapshot = std::move(snapshot)
                });

            info.saveInProgress = true;
            continue;
        }

        unloadList.emplace_back(
            info.chunk->getX(),
            info.chunk->getZ()
        );
    }

    for (auto [x, z] : unloadList) {
        unloadChunk(x, z);
    }
}