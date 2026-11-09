#include "../../include/sscanner.hpp"

namespace scanpp {
    bool sscanner::hasNextLine() {
        if (nextLine.valid) {
            return true;
        }

        size_t from = curPos;

        if (!readForward) {
            from = getNextLinePosition(tokenEnd);
        }

        if (from == _size && tokenStart == _size && tokenEnd == _size) {
            return false;
        }

        nextLine = findNextLine(from);
        return nextLine.valid;
    }

    bool sscanner::hasPrevLine() {
        if (prevLine.valid) {
            return true;
        }

        if (tokenStart == 0) {
            return false;
        }

        prevLine = findPrevLine(tokenStart);
        return prevLine.valid;
    }
}