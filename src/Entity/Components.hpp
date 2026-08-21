#pragma once

#include "Common.h"

struct PositionComponent {
	double x = 0.0, y = 0.0, z = 0.0;
	double motionX = 0.0, motionY = 0.0, motionZ = 0.0;

	float yaw = 0.0f, pitch = 0.0f;

	int32_t chunkX = 0, chunkZ = 0;

	bool isOnGround = true;

	double lastX = 0.0, lastY = 0.0, lastZ = 0.0;
};

struct GameplayComponent {
	std::string lastDeathWorld = "overworld";
	int32_t lastDeathX = 0, lastDeathY = 0, lastDeathZ = 0;
	bool hasDeathLocation = false;

	int32_t portalCooldownTicks = 0;

	uint8_t gameMode = 0;
	int8_t previousGameMode = -1;
};

struct StatsComponent {
	float health = 20.0f;

	int32_t foodLevel = 20;
	float foodSaturation = 5.0f;
	float foodExhaustion = 0.0f;

	int32_t totalExperience = 0;
};

struct PlayerAbilitiesComponent {
	bool invulnerable = false;
	bool flying = false;
	bool allowFlying = false;
	bool instabuild = false;

	float flyingSpeed = 0.05f;
	float walkingSpeed = 0.1f;
};

struct BlockBreakState {
	bool breaking = false;

	int32_t x = 0;
	int32_t y = 0;
	int32_t z = 0;

	float progress = 0.0f;
};