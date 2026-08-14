#pragma once

#include "ThreadSafeQueue.hpp"

class Server;

class ServerConsole {
private:
	ThreadSafeQueue<std::string> m_commandQueue;

	std::thread m_inputThread;
	std::atomic<bool> m_isRunning{ false };

	Server* m_server = nullptr;

	std::mutex m_consoleMutex;
	std::string m_inputBuffer;

public:
	~ServerConsole();

	void init(Server* server);
	void start();
	void stop();

	void processCommand();

	ThreadSafeQueue<std::string>& getCommandQueue();

private:
	void inputWorker();
};