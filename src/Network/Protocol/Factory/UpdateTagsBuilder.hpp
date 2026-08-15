#pragma once

#include "Common.h"
#include "Network/Packet/PacketWriter.hpp"
#include <unordered_set>
#include <filesystem>

class UpdateTagsBuilder {
public:
	struct RegistrySource {
		std::string registryId;

		std::filesystem::path registryFolder;

		std::filesystem::path tagsFolder;
	};

	static std::shared_ptr<std::vector<std::uint8_t>> build(
		std::int32_t packetId,
		const std::vector<RegistrySource>& registries);

private:
	struct TagValue {
		std::string id;
		bool isTagReference = false;
		bool required = true;
	};

	struct RawTag {
		bool replace = false;
		std::vector<TagValue> values;
	};

	using EntryIdMap =
		std::unordered_map<std::string, std::int32_t>;

	using RawTagMap =
		std::unordered_map<std::string, RawTag>;

	static EntryIdMap buildEntryIdMap(
		const std::filesystem::path& registryFolder);

	static RawTagMap loadRawTags(
		const std::filesystem::path& tagsFolder);

	static std::vector<std::int32_t> resolveTag(
		const std::string& tagId,
		const RawTagMap& rawTags,
		const EntryIdMap& entryIds,
		std::unordered_set<std::string>& resolving);

	static std::string fileToResourceLocation(
		const std::filesystem::path& root,
		const std::filesystem::path& file);

	static std::vector<std::filesystem::path> collectJsonFiles(
		const std::filesystem::path& folder);
};