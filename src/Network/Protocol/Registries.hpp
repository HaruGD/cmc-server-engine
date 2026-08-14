#pragma once

struct RegistryFolder {
	const char* registryId;
	const char* folder;
};

constexpr RegistryFolder registries[] = {
	{"minecraft:chat_type", "chat_type"},
	{"minecraft:worldgen/biome", "worldgen/biome"},
	{"minecraft:dialog", "dialog"},
	{"minecraft:damage_type", "damage_type"},

	{"minecraft:trim_material", "trim_material"},
	{"minecraft:trim_pattern", "trim_pattern"},
	{"minecraft:banner_pattern", "banner_pattern"},

	//{"minecraft:enchantment", "enchantment"},
	{"minecraft:painting_variant", "painting_variant"},
	{"minecraft:jukebox_song", "jukebox_song"},
	{"minecraft:instrument", "instrument"},

	{"minecraft:wolf_variant", "wolf_variant"},
	{"minecraft:wolf_sound_variant", "wolf_sound_variant"},

	{"minecraft:cat_variant", "cat_variant"},
	{"minecraft:cat_sound_variant", "cat_sound_variant"},

	{"minecraft:chicken_variant", "chicken_variant"},
	{"minecraft:chicken_sound_variant", "chicken_sound_variant"},

	{"minecraft:cow_variant", "cow_variant"},
	{"minecraft:cow_sound_variant", "cow_sound_variant"},

	{"minecraft:frog_variant", "frog_variant"},

	{"minecraft:pig_variant", "pig_variant"},
	{"minecraft:pig_sound_variant", "pig_sound_variant"},

	{"minecraft:zombie_nautilus_variant", "zombie_nautilus_variant"},

	{"minecraft:world_clock", "world_clock"},
	{"minecraft:timeline", "timeline"},

	{"minecraft:dimension_type", "dimension_type"}
};