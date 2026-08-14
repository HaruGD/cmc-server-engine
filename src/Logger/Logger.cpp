#include "Logger.hpp"
#include "Service/ServiceContainer.hpp"

void Logger::logInfo(const std::string& text, const std::string& owner) {
	auto& console = ServiceContainer::getConsoleManager();
	console.println("[" + getCurrentTime() + "] " + "[" + owner + "/INFO" + "]: " + text);
}

void Logger::logWarn(const std::string& text, const std::string& owner) {
	auto& console = ServiceContainer::getConsoleManager();
	console.println("\033[38;5;220m[" + getCurrentTime() + "] " + "[" + owner + "/WARN" + "]: " + text + "\033[0m");
}

void Logger::logError(const std::string& text, const std::string& owner) {
	auto& console = ServiceContainer::getConsoleManager();
	console.println("\033[31m[" + getCurrentTime() + "] " + "[" + owner + "/WARN" + "]: " + text + "\033[0m");
}

void Logger::logDebug(const std::string& text, const std::string& owner) {
	if (m_debugMod) {
		auto& console = ServiceContainer::getConsoleManager();
		console.println("[" + getCurrentTime() + "] " + "[" + owner + "/DEBUG" + "]: " + text);
	}
}

void Logger::logCmd(const std::string& text, const std::string& owner) {
	auto& console = ServiceContainer::getConsoleManager();
	console.println("[" + getCurrentTime() + "] " + "[" + owner + "/COMMAND" + "]: " + "(Unkown) " + text);
}