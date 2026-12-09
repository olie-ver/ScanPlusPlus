#include "../../include/sscanner.hpp"

#include <iostream>

namespace scanpp {
    bool sscanner::hasNextByte() {
        return curPos < _size;
    }

    bool sscanner::hasPrevByte() {
        return curPos > 0;
    }

    std::optional<std::byte> sscanner::getNextByte() {
        if (curPos < _size) {
            std::byte byte{std::bit_cast<unsigned char>(buffer[curPos])};
            curPos++;

            next.clear();
            prev.clear();
            nextLine.invalidate();
            prevLine.invalidate();
            
            return byte;
        }
        return std::nullopt;
    }

    std::optional<std::byte> sscanner::getPrevByte() {
        if (curPos > 0) {
            curPos--;
            std::byte byte{std::bit_cast<unsigned char>(buffer[curPos])};

            next.clear();
            prev.clear();
            nextLine.invalidate();
            prevLine.invalidate();

            return byte;
        }

        return std::nullopt;
    }
}