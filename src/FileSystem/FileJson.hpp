#pragma once

#include "Common.h"

using json = nlohmann::json;

class JsonLoader {
public:
	 static json loadJson(const std::string&);
	 static bool writeJson(const std::string&, const json&);
};