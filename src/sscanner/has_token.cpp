#include "../../include/sscanner.hpp"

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
            prev.clear();
            return false;
        }

        prev = findPrev(from);
        return !prev.empty();
    }
}