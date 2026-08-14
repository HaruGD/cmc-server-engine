#pragma once

#include "Common.h"

class Logger {
private:
    static std::string getCurrentTime() {
        auto now = std::chrono::system_clock::now();
        std::time_t now_c = std::chrono::system_clock::to_time_t(now);
        std::tm now_tm;

#if defined(_WIN32) || defined(_WIN64)
        localtime_s(&now_tm, &now_c);
#else
        localtime_r(&now_c, &now_tm);
#endif

        std::ostringstream oss;
        oss << std::put_time(&now_tm, "%H:%M:%S");
        return oss.str();
    }

    static const bool m_debugMod = false;

public:
	static void logInfo(const std::string& text, const std::string& owner);
    static void logWarn(const std::string& text, const std::string& owner);
    static void logError(const std::string& text, const std::string& owner);
    static void logDebug(const std::string& text, const std::string& owner);
    static void logCmd(const std::string& text, const std::string& owner);
};