#include "CommandReader.hpp"
#include "Service/ServiceContainer.hpp"

CommandReader::CommandReader(const std::string& buffer) : m_buffer(buffer) {}

Token CommandReader::nextToken() {
    if (cursor < m_buffer.size() && m_buffer[cursor] == ' ') {
        cursor++;
        if (cursor < m_buffer.size() && m_buffer[cursor] == ' ') {
            return {};
        }
    }

    if (cursor >= m_buffer.size()) {
        return {};
    }

    char firstChar = m_buffer[cursor];

    if (firstChar == '"') {
        size_t presentCursor = cursor;
        cursor++;

        while (cursor < m_buffer.size() && m_buffer[cursor] != '"') {
            cursor++;
        }

        if (cursor >= m_buffer.size()) {
            return {};
        }

        cursor++;
        return { CmdTokenType::String, m_buffer.substr(presentCursor, cursor - presentCursor) };
    }
    else if (firstChar == '@') {
        size_t presentCursor = cursor;
        cursor++;

        if (cursor >= m_buffer.size()) return {};

        char who = m_buffer[cursor];

        if (who == 'a' || who == 'e' || who == 'p' || who == 'r' || who == 's') {
            cursor++;

            if (cursor >= m_buffer.size() || m_buffer[cursor] == ' ') {
                return { CmdTokenType::Selector, m_buffer.substr(presentCursor, cursor - presentCursor) };
            }
            else if (m_buffer[cursor] == '[') {
                while (cursor < m_buffer.size() && m_buffer[cursor] != ']') {
                    cursor++;
                }

                if (cursor >= m_buffer.size()) {
                    return {};
                }

                cursor++;
                return { CmdTokenType::Selector, m_buffer.substr(presentCursor, cursor - presentCursor) };
            }
        }

        return {};
    }
    else if (firstChar == '~' || firstChar == '^') {
        size_t presentCursor = cursor;
        cursor++;

        while (cursor < m_buffer.size() && m_buffer[cursor] != ' ') {
            cursor++;
        }

        return { CmdTokenType::RelativeCoord, m_buffer.substr(presentCursor, cursor - presentCursor) };
    }
    else {
        size_t presentCursor = cursor;

        while (cursor < m_buffer.size() && m_buffer[cursor] != ' ') {
            cursor++;
        }

        std::string raw = m_buffer.substr(presentCursor, cursor - presentCursor);

        if (ServiceContainer::isNumber(raw)) {
            return { CmdTokenType::Number, raw };
        }

        return { CmdTokenType::Command, raw };
    }
}