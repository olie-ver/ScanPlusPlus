#include "../../include/sscanner.hpp"

#include <iostream>

namespace scanpp {
    std::string sscanner::getNext() {
        if (!next.empty()) {
            readForward = true;

            std::string retVal = std::move(next.token);
            cMin = next.first;
            cMax = next.last;
            curPos = next.last;

            clearCache();
            return retVal;
        }

        if (!readForward) { curPos = cMax + 1; }

        internal::Token token = findNext(curPos);

        cMin = token.first;
        cMax = token.last;
        curPos = token.last;

        readForward = true;

        clearCache();
        return token.token;
    }

    std::string sscanner::peekNext() {
        if (!next.empty()) { return next.token; }

        size_t from = curPos;

        if (!readForward) { from = cMax + 1; }

        next = findNext(from);
        return next.token;
    }

    bool sscanner::hasNext() {
        if (!next.empty()) { return true; }

        size_t from = curPos;

        if (!readForward) { from = cMax + 1; }

        next = findNext(from);
        return !next.empty();
    }

    std::string sscanner::getPrev() {
        if (!prev.empty()) {
            readForward = false;

            std::string retVal = std::move(prev.token);
            curPos = prev.first;
            cMin = prev.first;
            cMax = prev.last;

            clearCache();
            return retVal;
        }

        if (readForward) { curPos = cMin; }

        internal::Token token = findPrev(curPos);

        curPos = token.first;
        cMin = token.first;
        cMax = token.last;

        readForward = false;

        clearCache();
        return token.token;
    }

    std::string sscanner::peekPrev() {
        if (!prev.empty()) { return prev.token; }

        size_t from = curPos;

        if (readForward) { from = cMin - 1; }

        prev = findPrev(from);
        return prev.token;
    }

    bool sscanner::hasPrev() {
        if (!prev.empty()) { return true; }

        size_t from = curPos;

        if (readForward) { from = cMin - 1; }

        prev = findPrev(from);
        return !prev.empty();
    }
}