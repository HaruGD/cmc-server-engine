#pragma once

#include "Entity/Entity.hpp"

class ItemEntity : public Entity {
public:
	static inline const std::string typeName = "minecraft:item";

	void init() override {}

private:

};