#include "../../include/sscanner.hpp"

namespace scanpp {
    std::string sscanner::getNext() {
        if (next.empty()) {
            const size_t from = readForward ? curPos : cMax;
            next = findNext(from);
        }

        readForward = true;
        cMin = next.first;
        cMax = next.last;
        curPos = next.last;
        
        std::string retVal = std::move(next.token);
        clearCache();
        return retVal;
    }

    std::string sscanner::peekNext() {
                if (!hasNext()) { return ""; }
                const size_t from = readForward ? curPos : cMax;
                next = findNext(from);
                return next.token;
            }

    bool sscanner::hasNext() {
                if (!next.empty()) { return true; }
                const size_t from = readForward ? curPos : cMax;
                next = findNext(from);
                return !next.empty();
            }

    std::string sscanner::getPrev() {
        if (prev.empty()) {
            const size_t from = readForward ? cMin : curPos;
            prev = findPrev(from);
        }
        
        readForward = false;
        curPos = prev.first;
        cMin = prev.first;
        cMax = prev.last;

        std::string retVal = std::move(prev.token);
        clearCache();
        return retVal;
    }

    std::string sscanner::peekPrev() {
                if (!hasPrev()) { return ""; }
                const size_t from = readForward ? cMin : curPos;
                prev = findPrev(from);
                return prev.token;
            }

    bool sscanner::hasPrev() {
                if (!prev.empty()) { return true; }
                const size_t from = readForward ? cMin : curPos;
                prev = findPrev(from);
                return !prev.empty();
            }
}