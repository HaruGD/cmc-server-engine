#include "UpdateTagsBuilder.hpp"
#include "Network/Packet/PacketWriter.hpp"
#include <fstream>
#include <iostream>
#include <nlohmann/json.hpp>
#include <filesystem>

using json = nlohmann::json;
namespace fs = std::filesystem;

std::vector<fs::path> UpdateTagsBuilder::collectJsonFiles(
	const fs::path& folder)
{
	std::vector<fs::path> files;

	if (!fs::exists(folder)) {
		return files;
	}

	for (const auto& entry :
		fs::recursive_directory_iterator(folder))
	{
		if (!entry.is_regular_file()) {
			continue;
		}

		if (entry.path().extension() == ".json") {
			files.push_back(entry.path());
		}
	}

	// RegistryDataBuilder와 반드시 같은 정렬 방식이어야 한다.
	std::sort(
		files.begin(),
		files.end(),
		[](const fs::path& a, const fs::path& b) {
			return a.generic_string() < b.generic_string();
		});

	return files;
}

std::string UpdateTagsBuilder::fileToResourceLocation(
	const fs::path& root,
	const fs::path& file)
{
	fs::path relative = fs::relative(file, root);
	relative.replace_extension();

	return "minecraft:" + relative.generic_string();
}

UpdateTagsBuilder::EntryIdMap
UpdateTagsBuilder::buildEntryIdMap(
	const fs::path& registryFolder)
{
	EntryIdMap ids;

	const auto files = collectJsonFiles(registryFolder);

	for (std::size_t i = 0; i < files.size(); ++i) {
		const std::string resourceId =
			fileToResourceLocation(registryFolder, files[i]);

		ids.emplace(
			resourceId,
			static_cast<std::int32_t>(i));
	}

	return ids;
}

UpdateTagsBuilder::RawTagMap
UpdateTagsBuilder::loadRawTags(
	const fs::path& tagsFolder)
{
	RawTagMap tags;

	for (const auto& file : collectJsonFiles(tagsFolder)) {
		std::ifstream input(file);

		if (!input) {
			throw std::runtime_error(
				"Failed to open tag file: " +
				file.string());
		}

		json root;
		input >> root;

		RawTag tag;
		tag.replace = root.value("replace", false);

		if (root.contains("values") &&
			root["values"].is_array())
		{
			for (const auto& value : root["values"]) {
				TagValue parsed;

				if (value.is_string()) {
					parsed.id = value.get<std::string>();
				}
				else if (value.is_object()) {
					parsed.id =
						value.at("id").get<std::string>();

					parsed.required =
						value.value("required", true);
				}
				else {
					throw std::runtime_error(
						"Invalid tag value in: " +
						file.string());
				}

				if (!parsed.id.empty() &&
					parsed.id.front() == '#')
				{
					parsed.isTagReference = true;
					parsed.id.erase(parsed.id.begin());
				}

				tag.values.push_back(std::move(parsed));
			}
		}

		const std::string tagId =
			fileToResourceLocation(tagsFolder, file);

		tags.emplace(tagId, std::move(tag));
	}

	return tags;
}

std::vector<std::int32_t>
UpdateTagsBuilder::resolveTag(
	const std::string& tagId,
	const RawTagMap& rawTags,
	const EntryIdMap& entryIds,
	std::unordered_set<std::string>& resolving)
{
	const auto tagIt = rawTags.find(tagId);

	if (tagIt == rawTags.end()) {
		throw std::runtime_error(
			"Referenced tag does not exist: " + tagId);
	}

	if (!resolving.insert(tagId).second) {
		throw std::runtime_error(
			"Circular tag reference: " + tagId);
	}

	std::vector<std::int32_t> result;
	std::unordered_set<std::int32_t> addedIds;

	for (const TagValue& value : tagIt->second.values) {
		if (value.isTagReference) {
			const auto referenced = rawTags.find(value.id);

			if (referenced == rawTags.end()) {
				if (value.required) {
					throw std::runtime_error(
						"Missing required tag: " +
						value.id);
				}

				continue;
			}

			auto nestedIds = resolveTag(
				value.id,
				rawTags,
				entryIds,
				resolving);

			for (const std::int32_t id : nestedIds) {
				if (addedIds.insert(id).second) {
					result.push_back(id);
				}
			}

			continue;
		}

		const auto entryIt = entryIds.find(value.id);

		if (entryIt == entryIds.end()) {
			if (value.required) {
				throw std::runtime_error(
					"Missing registry entry: " +
					value.id +
					" required by tag " +
					tagId);
			}

			continue;
		}

		if (addedIds.insert(entryIt->second).second) {
			result.push_back(entryIt->second);
		}
	}

	resolving.erase(tagId);
	return result;
}

std::shared_ptr<std::vector<std::uint8_t>>
UpdateTagsBuilder::build(
	std::int32_t packetId,
	const std::vector<RegistrySource>& registries)
{
	PacketWriter writer;

	struct BuiltRegistry {
		std::string registryId;

		std::vector<
			std::pair<
			std::string,
			std::vector<std::int32_t>
			>
		> tags;
	};

	std::vector<BuiltRegistry> builtRegistries;

	for (const RegistrySource& source : registries) {
		if (!fs::exists(source.tagsFolder)) {
			//std::cout
			//	<< "[UpdateTags] Skipping missing folder: "
			//	<< source.tagsFolder.string()
			//	<< '\n';

			continue;
		}

		const EntryIdMap entryIds =
			buildEntryIdMap(source.registryFolder);

		const RawTagMap rawTags =
			loadRawTags(source.tagsFolder);

		BuiltRegistry built;
		built.registryId = source.registryId;

		std::vector<std::string> tagIds;
		tagIds.reserve(rawTags.size());

		for (const auto& [tagId, tag] : rawTags) {
			tagIds.push_back(tagId);
		}

		std::sort(tagIds.begin(), tagIds.end());

		for (const std::string& tagId : tagIds) {
			std::unordered_set<std::string> resolving;

			auto numericIds = resolveTag(
				tagId,
				rawTags,
				entryIds,
				resolving);

			built.tags.emplace_back(
				tagId,
				std::move(numericIds));
		}

		//std::cout
		//	<< "[UpdateTags] "
		//	<< built.registryId
		//	<< ": entries="
		//	<< entryIds.size()
		//	<< ", tags="
		//	<< built.tags.size()
		//	<< '\n';

		builtRegistries.push_back(std::move(built));
	}

	writer.writeVarInt(
		static_cast<std::int32_t>(
			builtRegistries.size()));

	for (const BuiltRegistry& registry :
		builtRegistries)
	{
		writer.writeString(registry.registryId);

		writer.writeVarInt(
			static_cast<std::int32_t>(
				registry.tags.size()));

		for (const auto& [tagId, numericIds] :
			registry.tags)
		{
			writer.writeString(tagId);

			writer.writeVarInt(
				static_cast<std::int32_t>(
					numericIds.size()));

			for (const std::int32_t id : numericIds) {
				writer.writeVarInt(id);
			}
		}
	}

	return writer.build(packetId);
}