#pragma once

#include <string>

enum class CmdTokenType {
	Command,
	String,
	Number,
	Selector,
	RelativeCoord,
	Unknown
};

struct Token {
	CmdTokenType type = CmdTokenType::Unknown;
	std::string rawValue = "";
};