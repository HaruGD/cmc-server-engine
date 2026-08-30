#pragma once

#include "FileSystem/FileJson.hpp"
#include "Entity/Player/PlayerData.hpp"

class PlayerDataSaveAndLoader {
public:
	static void savePlayerData(const PlayerData& playerData) {
		json j;

		j["uuid"] = playerData.uuid;
		j["worldName"] = playerData.worldName;
		j["pos"]["x"] = playerData.x;
		j["pos"]["y"] = playerData.y;
		j["pos"]["z"] = playerData.z;
		j["last"]["pos"]["x"] = playerData.lastX;
		j["last"]["pos"]["y"] = playerData.lastY;
		j["last"]["pos"]["z"] = playerData.lastZ;
		j["motion"]["x"] = playerData.motionX;
		j["motion"]["y"] = playerData.motionY;
		j["motion"]["z"] = playerData.motionZ;
		j["angle"]["yaw"] = playerData.yaw;
		j["angle"]["pitch"] = playerData.pitch;
		j["health"] = playerData.health;
		j["food"]["level"] = playerData.foodLevel;
		j["food"]["saturation"] = playerData.foodSaturation;
		j["food"]["exhaustion"] = playerData.foodExhaustion;
		j["experience"] = playerData.totalExperience;
		j["inventory"]["selected_slot"] = playerData.selectedSlot;
		
		j["inventory"]["slots"] = json::array();

		for (const auto& slot : playerData.inventory) {
			json slotJson;

			slotJson["item_id"] = slot.itemId;
			slotJson["count"] = slot.count;
			
			slotJson["components"] = slot.components.toJson();

			j["inventory"]["slots"].push_back(std::move(slotJson));
		}

		j["last_death"]["has"] = playerData.hasDeathLocation;
		j["last_death"]["pos"]["x"] = playerData.lastDeathX;
		j["last_death"]["pos"]["y"] = playerData.lastDeathY;
		j["last_death"]["pos"]["z"] = playerData.lastDeathZ;
		j["last_death"]["world"] = playerData.lastDeathWorld;

		j["portal_cooldown"]["tick"] = playerData.portalCooldownTicks;

		j["gamemode"] = playerData.gameMode;
		j["previous_gamemode"] = playerData.previousGameMode;

		j["flying"] = playerData.flying;

		JsonLoader::writeJson("player/" + playerData.uuid + ".dat", j);
	}

	[[nodiscard]] static bool hasPlayerData(const std::string& uuid) {
		return std::filesystem::exists("player/" + uuid + ".dat");
	}

	[[nodiscard]] static std::optional<PlayerData> loadPlayerData(const std::string& uuid) {
		if (!hasPlayerData(uuid)) return std::nullopt;

		try {
			json j = JsonLoader::loadJson("player/" + uuid + ".dat");
			PlayerData data{};
			data.uuid = uuid;

			data.worldName = j.value("worldName", "overworld");

			data.x = j["pos"].value("x", 0.0);
			data.y = j["pos"].value("y", 0.0);
			data.z = j["pos"].value("z", 0.0);

			data.motionX = j["motion"].value("x", 0.0);
			data.motionY = j["motion"].value("y", 0.0);
			data.motionZ = j["motion"].value("z", 0.0);

			data.lastX = j["last"]["pos"].value("x", 0.0);
			data.lastY = j["last"]["pos"].value("y", 0.0);
			data.lastZ = j["last"]["pos"].value("z", 0.0);

			data.yaw = j["angle"].value("yaw", 0.0f);
			data.pitch = j["angle"].value("pitch", 0.0f);

			data.health = j.value("health", 20.0f);

			data.foodLevel = j["food"].value("level", 20);
			data.foodSaturation = j["food"].value("saturation", 5.0f);
			data.foodExhaustion = j["food"].value("exhaustion", 0.0f);

			data.totalExperience = j.value("experience", 0);
			data.selectedSlot = j["inventory"].value("selected_slot", 0);

			data.inventory.fill(ItemStack{});

			if (j["inventory"].contains("slots") && j["inventory"]["slots"].is_array()) {
				const auto& slots = j["inventory"]["slots"];
				const std::size_t count = std::min(slots.size(), data.inventory.size());

				for (std::size_t i = 0; i < count; ++i) {
					data.inventory[i].itemId = slots[i].value("item_id", 0);
					data.inventory[i].count = slots[i].value("count", 0);

					data.inventory[i].components.fromJson(slots[i].value("components", nlohmann::json::object()));
				}
			}

			data.hasDeathLocation = j["last_death"].value("has", false);
			data.lastDeathX = j["last_death"]["pos"].value("x", 0);
			data.lastDeathY = j["last_death"]["pos"].value("y", 0);
			data.lastDeathZ = j["last_death"]["pos"].value("z", 0);
			data.lastDeathWorld = j["last_death"].value("world", "overworld");

			data.portalCooldownTicks = j["portal_cooldown"].value("tick", 0);
			data.gameMode = j.value("gamemode", 0);
			data.previousGameMode = j.value("previous_gamemode", -1);

			data.flying = j.value("flying", false);

			if (data.selectedSlot >= 9) data.selectedSlot = 0;

			return data;
		}
		catch (const std::exception&) {
			return std::nullopt;
		}
	}
};