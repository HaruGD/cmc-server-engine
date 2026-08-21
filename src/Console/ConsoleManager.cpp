#include "ConsoleManager.hpp"
#include <conio.h>
#include <iostream>

void ConsoleManager::run() {
    {
        std::lock_guard lock(m_mutex);
        redrawInput();
    }

    while (m_running) {
        if (!_kbhit()) {
            std::this_thread::sleep_for(
                std::chrono::milliseconds(10)
            );
            continue;
        }

        int ch = _getch();

        std::lock_guard lock(m_mutex);

        // Enter
        if (ch == '\r') {
            std::cout << '\n';

            submitCommand();

            if (m_running) {
                redrawInput();
            }

            continue;
        }

        // Backspace
        if (ch == '\b') {
            if (!m_inputBuffer.empty()) {
                m_inputBuffer.pop_back();
                redrawInput();
            }

            continue;
        }

        // special key
        if (ch == 0 || ch == 224) {
            if (_kbhit()) {
                _getch();
            }

            continue;
        }

        // normal char
        if (ch >= 32 && ch <= 126) {
            m_inputBuffer.push_back(
                static_cast<char>(ch)
            );

            std::cout << static_cast<char>(ch);
            std::cout.flush();
        }
    }
}

void ConsoleManager::print(std::string_view text) {
    std::lock_guard lock(m_mutex);

    clearInputLine();

    std::cout << text;
    std::cout.flush();

    if (m_running) {
        redrawInput();
    }
}

void ConsoleManager::println(std::string_view text) {
    std::lock_guard lock(m_mutex);

    clearInputLine();

    std::cout << text << '\n';

    if (m_running) {
        redrawInput();
    }
    
}

bool ConsoleManager::pollCommand(std::string& command) {
    std::lock_guard lock(m_mutex);

    if (m_commands.empty()) {
        return false;
    }

    command = std::move(m_commands.front());
    m_commands.pop();

    return true;
}

void ConsoleManager::clearInputLine() {
    std::cout << "\r\033[2K";
}

void ConsoleManager::redrawInput() {
    clearInputLine();

    std::cout << "> " << m_inputBuffer;
    std::cout.flush();
}

void ConsoleManager::submitCommand() {
    if (!m_inputBuffer.empty()) {
        m_commands.push(std::move(m_inputBuffer));
        m_inputBuffer.clear();
    }
}

void ConsoleManager::stop() {
    m_running = false;

    std::lock_guard lock(m_mutex);
    clearInputLine();
}