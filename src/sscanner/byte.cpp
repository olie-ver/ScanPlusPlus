#include "../../include/sscanner.hpp"

#include <iostream>

namespace scanpp {
    bool sscanner::hasNextByte() {
        if (!readForward) {
            return tokenEnd + 1 < _size;
        }
        return curPos + 1 < _size;
    }

    bool sscanner::hasPrevByte() {
        if (readForward) {
            return tokenStart - 1 != -1 && tokenStart - 1 >= 0;
        }
        return curPos != -1 && curPos - 1 != -1;
    }

    std::optional<std::byte> sscanner::getNextByte() {
        if (hasNextByte()) {
            if (!readForward) {
                curPos = tokenEnd;
            }

            curPos++;
            std::byte byte{std::bit_cast<unsigned char>(buffer[curPos])};

            tokenStart = curPos;
            tokenEnd = curPos;

            // std::cout << "buffer[curPos]: " << buffer[curPos] << std::endl;

            next.clear();
            prev.clear();
            nextLine.invalidate();
            prevLine.invalidate();
        
            return byte;
        }
        return std::nullopt;
    }

    std::optional<std::byte> sscanner::getPrevByte() {
        if (hasPrevByte()) {
            if (readForward) {
                curPos = tokenStart;
            }

            curPos--;
            std::byte byte{std::bit_cast<unsigned char>(buffer[curPos])};

            tokenStart = curPos;
            tokenEnd = curPos;

            next.clear();
            prev.clear();
            nextLine.invalidate();
            prevLine.invalidate();

            return byte;
        }

        return std::nullopt;
    }
}