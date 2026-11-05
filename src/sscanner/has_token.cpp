#include "../../include/sscanner.hpp"

#include <iostream>

namespace scanpp {
    bool sscanner::hasNext() {
        if (!next.empty()) {
            return true;
        }

        long long from = curPos;
        if (!readForward) {
            from = tokenEnd;
        }

        if (from >= _size) {
            next.clear();
            return false;
        }

        next = findNext(from);
        curPos = from;
        return !next.empty();
    }

    bool sscanner::hasPrev() {
        if (!prev.empty()) {
            return true;
        }

        long long from = curPos;
        if (readForward) {
            from = tokenStart;
        }

        if (from <= 0) {
            return false;
        }

        prev = findPrev(from);
        curPos = from;
        return !prev.empty();
    }
}