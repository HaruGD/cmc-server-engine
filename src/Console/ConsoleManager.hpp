#pragma once

#include "Common.h"
#include <Queue>
#include <mutex>
#include <atomic>

class ConsoleManager {
public:
    void run();

    void print(std::string_view text);
    void println(std::string_view text);

    bool pollCommand(std::string& command);

    void stop();

private:
    void clearInputLine();
    void redrawInput();
    void submitCommand();

private:
    std::mutex m_mutex;

    std::string m_inputBuffer;
    std::queue<std::string> m_commands;

    std::atomic_bool m_running{ true };
};