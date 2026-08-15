#pragma once

#include "Common.h"
#include "World/WorldManager/WorldManager.hpp"
#include "Console/ServerConsole.hpp"
#include "asio.hpp"

using asio::ip::tcp;

class Server {
public:
	Server();

	bool initialize();
	void run();
	void shutdown();

	WorldManager& getWorldManager() noexcept;
	const WorldManager& getWorldManager() const noexcept;

	bool isRunning();

private:
	void doAccept();

	void startTickLoop();
	void scheduleNextTick();
	void tick();

	asio::io_context ioContext_;
	tcp::acceptor acceptor_;
	asio::steady_timer tickTimer_;

	WorldManager worldManager_;

	bool running_ = false;

	std::chrono::steady_clock::time_point nextTickTime_;
};