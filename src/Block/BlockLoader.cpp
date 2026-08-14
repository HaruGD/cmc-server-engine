#include "BlockLoader.hpp"
#include "BlockRegistry.hpp"
#include "FileSystem/FileJson.hpp"

uint32_t BlockLoader::findMaxBlockStateId(const Json& registries) {
    uint32_t maxId = 0;

    for (const auto& registry : registries) {
        for (const auto& state : registry["states"]) {
            if (maxId > state["id"]) {
                maxId = state["id"];
            }
        }
    }

    return maxId;
}

void BlockLoader::loadBlocks(
    BlockRegistry& registry,
    const Json& blocks
) {
    for (auto& [name, blockJson] : blocks.items()) {
        BlockInfo baseBlockInfo;

        baseBlockInfo.name = name;
        if (blockJson.contains("definition"))
            baseBlockInfo.definition = blockJson["definition"];

        baseBlockInfo.defaultState = findDefaultState(blockJson);

        if (blockJson.contains("properties")) {
            for (auto& [propertyName, values] : blockJson["properties"].items()) {
                BlockPropertyInfo blockPropertyInfo;

                blockPropertyInfo.name = propertyName;

                for (auto& state : values) {
                    blockPropertyInfo.values.push_back(state);
                }

                baseBlockInfo.properties.push_back(blockPropertyInfo);
            }
        }

        for (auto& state : blockJson["states"]) {
            BlockInfo blockInfo = baseBlockInfo;

            blockInfo.id = state["id"];

            if (state.contains("properties"))
                blockInfo.state = state["properties"];

            registry.registerBlock(blockInfo);
        }
    }
}

uint16_t BlockLoader::findDefaultState(
    const Json& block
) {
    for (auto& state : block["states"]) {
        if (state.value("default", false))
            return state["id"];
    }
    return 65535;
}

bool BlockLoader::load(
    BlockRegistry& registry,
    const std::string& blocksPath
) {
    Json blocks = JsonLoader::loadJson(blocksPath);

    if (blocks.is_null()) {
        return false;
    }

    registry.reset(findMaxBlockStateId(blocks));

    loadBlocks(registry, blocks);

    return true;
}