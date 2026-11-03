#include "../../include/sscanner.hpp"

namespace scanpp {
    bool sscanner::hasNext() {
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