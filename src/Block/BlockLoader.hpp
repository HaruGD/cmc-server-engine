#pragma once

#include "Common.h"
#include <nlohmann/json.hpp>

using Json = nlohmann::json;

class BlockRegistry;

class BlockLoader {
public:
	static bool load(
		BlockRegistry& registry,
		const std::string& blocksPath
	);

private:
    static uint32_t findMaxBlockStateId(const Json& registries);

    static void loadBlocks(
        BlockRegistry& registry,
        const Json& blocks
    );

    static uint16_t findDefaultState(
        const Json& block
    );
};