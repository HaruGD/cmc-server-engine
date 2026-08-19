#include "ServerConsole.hpp"
#include "Core/Server.hpp"
#include "Service/ServiceContainer.hpp"
#include "Logger/Logger.hpp"
#include <thread>
#include <string_view>
#include <ranges>
#include "Entity/Player/Player.hpp"
#include "Network/Session/Session.hpp"
#include <iostream>

ServerConsole::~ServerConsole() {
	m_isRunning = false;

	if (m_inputThread.joinable()) {
		m_inputThread.join();
	}
}

void ServerConsole::inputWorker() {
	ServiceContainer::getConsoleManager().run();
}

void ServerConsole::init(Server* server) {
	m_server = server;
}

void ServerConsole::start() {
	m_isRunning = true;
	m_inputThread = std::thread(&ServerConsole::inputWorker, this);
}

void ServerConsole::stop() {
	if (!m_isRunning.exchange(false)) {
		return;
	}

	ServiceContainer::getConsoleManager().stop();

	if (m_inputThread.joinable()) {
		m_inputThread.join();
	}
}

ThreadSafeQueue<std::string>& ServerConsole::getCommandQueue() {
	return m_commandQueue;
}

void ServerConsole::processCommand() {
	std::string command;

	auto& console =
		ServiceContainer::getConsoleManager();

	while (console.pollCommand(command)) {
		if (command == "stop" || command == "stop " || command == "stop  " || command == " stop" || command == "  stop" || command == " stop ") {
			m_server->shutdown();
			break;
		}
		else {
			Player* player = m_server->getWorldManager().getPlayer(command);
			player = nullptr;
			//std::cout << "Console player: " << player << std::endl;
			if (player) {
				Logger::logInfo(player->getName() + " kicked", "Command");
				player->getSession()->onDisconnect();
			}
			else {
				Logger::logCmd(command, "Console");
			}
		}
	}
}