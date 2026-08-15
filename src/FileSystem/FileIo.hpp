#pragma once

#include "Common.h"
#include <filesystem>

class FileIO {
public:
	static bool exists(const std::filesystem::path& path);
	static std::optional<std::string> readText(const std::filesystem::path& path);
	static bool writeText(const std::filesystem::path& path, const std::string& text);
};