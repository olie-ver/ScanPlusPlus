#include "../../include/sscanner.hpp"

namespace scanpp {
    bool sscanner::hasNextByte() {
        if (!readForward) { return cMax != _size; }
        return curPos != _size;
    }

    bool sscanner::hasPrevByte() {
        if (readForward) { return cMin != 0; }
        return curPos != 0;
    }

    std::optional<std::byte> sscanner::getNextByte() {
        if (!readForward) { curPos = cMax; }

        readForward = true;

        cMin = curPos;
        cMax = curPos;
        
        if (curPos != _size) {
            std::byte retVal = std::byte(static_cast<unsigned char>(buffer[curPos]));

            curPos++;
            cMax = curPos;

            return retVal;
        }

        return std::nullopt;
    }

    std::optional<std::byte> sscanner::getPrevByte() {
        if (readForward) { curPos = cMin; }

        readForward = false;

        cMax = curPos;
        cMin = curPos;

        if (curPos != 0) {
            std::byte retVal = std::byte(static_cast<unsigned char>(buffer[curPos - 1]));
            
            curPos--;
            cMin = curPos;

            return retVal;
        }

        return std::nullopt;
    }
}