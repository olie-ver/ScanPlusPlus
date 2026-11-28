#include "../../include/iscanner.hpp"
#include "../../include/internal/check_type.hpp"

#include <iostream>

namespace scanpp {
    std::optional<char> iscanner::getFirstChar() {
        if (hasFirstChar()) {
            next.clear();
            prev.clear();

            readForward = true;

            curPos = 0;
            tokenStart = 0;
            tokenEnd = 0;

            return buffer[0];
        }

        return std::nullopt;
    }

    std::optional<char> iscanner::getNextChar() {
        if (hasNextChar()) {
            next.clear();
            prev.clear();

            readForward = true;

            curPos++;
            tokenStart = curPos;
            tokenEnd = curPos;

            return buffer[curPos];
        }

        return std::nullopt;
    }

    std::optional<char> iscanner::getPrevChar() {
        if (hasPrevChar()) {
            curPos--;

            tokenStart = curPos;
            tokenEnd = curPos;
            readForward = false;

            next.clear();
            prev.clear();

            return buffer[curPos];
        }

        return std::nullopt;
    }

    std::optional<char> iscanner::getLastChar() {
        if (hasLastChar()) {
            curPos = buffer.size() - 2;
            tokenStart = curPos;
            tokenEnd = curPos;

            readForward = false;

            next.clear();
            prev.clear();
            return buffer[buffer.size() - 2];
        }

        return std::nullopt;
    }

    std::optional<unsigned char> iscanner::getFirstUChar() {
        if (hasFirstUChar()) {
            next.clear();
            prev.clear();

            readForward = true;

            curPos = 0;
            tokenStart = 0;
            tokenEnd = 0;

            return buffer[0];
        }

        return std::nullopt;
    }

    std::optional<unsigned char> iscanner::getNextUChar() {
        if (hasNextUChar()) {
            next.clear();
            prev.clear();

            readForward = true;

            curPos++;
            tokenStart = curPos;
            tokenEnd = curPos;

            return buffer[curPos];
        }

        return std::nullopt;
    }

    std::optional<unsigned char> iscanner::getPrevUChar() {
        if (hasPrevUChar()) {
            curPos--;
            tokenStart = curPos;
            tokenEnd = curPos;
            readForward = false;

            next.clear();
            prev.clear();
            return buffer[curPos];
        }

        return std::nullopt;
    }

    std::optional<unsigned char> iscanner::getLastUChar() {
        if (hasLastUChar()) {
            curPos = buffer.size() - 2;
            tokenStart = curPos;
            tokenEnd = curPos;
            readForward = false;

            next.clear();
            prev.clear();
            return buffer.back();
        }

        return std::nullopt;
    }
}