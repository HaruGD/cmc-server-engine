#pragma once

#include "Common.h"

class CommandManager {
private:
	std::queue<std::string> m_commands;

public:
	bool executeCommand();
	void addCommand(std::string command);

};