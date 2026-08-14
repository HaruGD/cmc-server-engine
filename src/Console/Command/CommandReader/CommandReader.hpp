#pragma once

#include "Common.h"
#include "Token.hpp"

class CommandReader {
public:
	CommandReader(const std::string& buffer);

	Token nextToken();

private:
	std::string m_buffer;
	int cursor = 0;
};