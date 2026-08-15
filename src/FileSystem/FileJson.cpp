#include "FileJson.hpp"
#include "FileIo.hpp"
#include <iostream>

json JsonLoader::loadJson(const std::string& path) {
	auto text = FileIO::readText(path);

	if (!text) {
		return nullptr;
	}

	try {
		return json::parse(*text);
	}
	catch (const json::exception& error) {
		std::cerr << "[JsonLoader] Failed to parse Json: " << path << " - " << error.what() << std::endl;
		return nullptr;
	}
}

bool JsonLoader::writeJson(const std::string& path, const json& data) {
	return FileIO::writeText(path, data.dump(2));
}
