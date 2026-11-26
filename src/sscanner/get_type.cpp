#include "../../include/sscanner.hpp"

#include <iostream>

namespace scanpp {
    std::optional<char> sscanner::getFirstChar() {
        if (_size > 0) {
            curPos = 0;
            tokenStart = 0;
            tokenEnd = 0;
            readForward = true;
            
            next.clear();
            prev.clear();

            return buffer[0];
        }

        return std::nullopt;
    }

    std::optional<char> sscanner::getNextChar() {
        if (hasNextChar()) {
            curPos++;
            tokenStart = curPos;
            tokenEnd = curPos;
            readForward = true;

            next.clear();
            prev.clear();
            return buffer[curPos];
        }

        return std::nullopt;
    }

    std::optional<char> sscanner::getPrevChar() {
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
    
    std::optional<char> sscanner::getLastChar() {
        if (_size > 0) {
            curPos = _size - 1;
            tokenStart = _size;
            tokenEnd = _size;
            readForward = false;

            next.clear();
            prev.clear();
            return buffer[_size - 1];
        }
        return std::nullopt;
    }

    std::optional<unsigned char> sscanner::getFirstUChar() {
        if (_size > 0) {
            curPos = 0;
            tokenStart = 0;
            tokenEnd = 0;
            readForward = true;
            
            next.clear();
            prev.clear();

            return std::bit_cast<unsigned char>(buffer[0]);
        }

        return std::nullopt;
    }

    std::optional<unsigned char> sscanner::getNextUChar() {
        if (hasNextUChar()) {
            curPos++;
            tokenStart = curPos;
            tokenEnd = curPos;
            readForward = true;

            next.clear();
            prev.clear();
            return std::bit_cast<unsigned char>(buffer[curPos]);
        }

        return std::nullopt;
    }

    std::optional<unsigned char> sscanner::getPrevUChar() {
        if (hasPrevUChar()) {
            curPos--;
            tokenStart = curPos;
            tokenEnd = curPos;
            readForward = false;

            next.clear();
            prev.clear();
            return std::bit_cast<unsigned char>(buffer[curPos]);
        }

        return std::nullopt;
    }
    
    std::optional<unsigned char> sscanner::getLastUChar() {
        if (_size > 0) {
            curPos = _size - 1;
            tokenStart = _size;
            tokenEnd = _size;
            readForward = false;

            next.clear();
            prev.clear();
            return std::bit_cast<unsigned char>(buffer[_size - 1]);
        }
        return std::nullopt;
    }
}