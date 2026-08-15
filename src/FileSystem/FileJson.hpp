#pragma once

#include "Common.h"
#include <nlohmann/json.hpp>

using json = nlohmann::json;

class JsonLoader {
public:
	 static json loadJson(const std::string&);
	 static bool writeJson(const std::string&, const json&);
};