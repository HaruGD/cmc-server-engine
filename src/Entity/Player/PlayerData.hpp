#pragma once

#include "Common.h"
#include "Item/ItemInfo.hpp"

struct PlayerData {
	std::string uuid;

	std::string worldName = "overworld";

	double x = 0.0, y = 0.0, z = 0.0;
	double motionX = 0.0, motionY = 0.0, motionZ = 0.0;

	double lastX = 0.0, lastY = 0.0, lastZ = 0.0;

	float yaw = 0.0f, pitch = 0.0f;

	float health = 20.0f;

	int32_t foodLevel = 20;
	float foodSaturation = 5.0f;
	float foodExhaustion = 0.0f;

	int32_t totalExperience = 0;

	uint8_t selectedSlot = 0;

	std::array<ItemStack, 41> inventory{};

	std::string lastDeathWorld = "overworld";
	int32_t lastDeathX = 0, lastDeathY = 0, lastDeathZ = 0;
	bool hasDeathLocation = false;

	int32_t portalCooldownTicks = 0;

	uint8_t gameMode = 0;
	int8_t previousGameMode = -1;

	bool flying = false;
};