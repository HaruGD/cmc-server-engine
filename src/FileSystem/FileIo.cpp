#include "FileIo.hpp"
#include <fstream>
#include <filesystem>

bool FileIO::exists(const std::filesystem::path& path) {
	std::error_code error;

	return std::filesystem::exists(path, error) && !error;
}

std::optional<std::string> FileIO::readText(const std::filesystem::path& path) {
	std::ifstream file(path, std::ios::binary);

	if (!file.is_open()) {
		throw std::runtime_error("Failed to open file: " + path.string());
		return std::nullopt;
	}

	std::ostringstream stream;
	stream << file.rdbuf();

	if (file.bad()) {
		return std::nullopt;
	}

	return stream.str();
}

bool FileIO::writeText(const std::filesystem::path& path, const std::string& text) {
	std::error_code error;

	const auto parent = path.parent_path();

	if (!parent.empty()) {
		std::filesystem::create_directories(parent, error);

		if (error) {
			return false;
		}
	}

	std::ofstream file(
		path,
		std::ios::binary | std::ios::trunc
	);

	if (!file.is_open()) {
		return false;
	}

	file.write(
		text.data(),
		static_cast<std::streamsize>(text.size())
	);

	return file.good();
}
