#include "CommandManager.hpp"
#include "Console/Command/CommandReader/CommandReader.hpp"
#include "Service/ServiceContainer.hpp"

void CommandManager::addCommand(std::string command) {
	m_commands.push(command);
}

bool CommandManager::executeCommand() {
	return false;
}