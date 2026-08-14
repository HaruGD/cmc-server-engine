#include "Common.h"
#include "Logger/Logger.hpp"
#include "Core/Server.hpp"

#ifdef _WIN32
#include <windows.h>

void enableVTMode() {
	HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
	if (hOut == INVALID_HANDLE_VALUE) return;

	DWORD dwMode = 0;
	if (!GetConsoleMode(hOut, &dwMode)) return;

	dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
	SetConsoleMode(hOut, dwMode);
}
#endif

int main() {
#ifdef _WIN32
	enableVTMode();
#endif

	Logger::logInfo("Server entered the main function.", "Main");

	Server server;

	if (!server.initialize()) {
		return 1;
	}

	server.run();

	return 0;
}
