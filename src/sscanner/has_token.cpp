#include "../../include/sscanner.hpp"

#include <iostream>

namespace scanpp {
    bool sscanner::hasNext() {
        if (!next.empty()) {
            return true;
        }

        size_t from = curPos;
        if (!readForward) {
            from = tokenEnd;
        }

        if (from >= _size && from != -1) {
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

        size_t from = curPos;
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