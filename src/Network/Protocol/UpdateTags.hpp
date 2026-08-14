#pragma once

#include "Network/Protocol/Factory/UpdateTagsBuilder.hpp"

inline const std::filesystem::path minecraftData = "data";

inline const std::vector<UpdateTagsBuilder::RegistrySource> updateTags = {
	// ============================================================
	// Static registries
	// ============================================================

	//{
	//	"minecraft:block",
	//	minecraftData / "block",
	//	minecraftData / "tags/block"
	//},
	//{
	//	"minecraft:item",
	//	minecraftData / "item",
	//	minecraftData / "tags/item"
	//},
	//{
	//	"minecraft:fluid",
	//	minecraftData / "fluid",
	//	minecraftData / "tags/fluid"
	//},
	//{
	//	"minecraft:entity_type",
	//	minecraftData / "entity_type",
	//	minecraftData / "tags/entity_type"
	//},
	//{
	//	"minecraft:game_event",
	//	minecraftData / "game_event",
	//	minecraftData / "tags/game_event"
	//},

	// ============================================================
	// Dynamic registries
	// ============================================================

	{
		"minecraft:damage_type",
		minecraftData / "damage_type",
		minecraftData / "tags/damage_type"
	},
	{
		"minecraft:timeline",
		minecraftData / "timeline",
		minecraftData / "tags/timeline"
	},
	{
		"minecraft:banner_pattern",
		minecraftData / "banner_pattern",
		minecraftData / "tags/banner_pattern"
	},
	{
		"minecraft:dialog",
		minecraftData / "dialog",
		minecraftData / "tags/dialog"
	}
	//{
	//	"minecraft:enchantment",
	//	minecraftData / "enchantment",
	//	minecraftData / "tags/enchantment"
	//}
};