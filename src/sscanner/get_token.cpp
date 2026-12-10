#include "../../include/sscanner.hpp"

#include <iostream>

namespace scanpp {
    std::string sscanner::getFirst() {
        internal::Token token = findNext(0);

        curPos = token.tokenEnd;
        tokenEnd = token.tokenEnd;
        tokenStart = token.tokenStart;

        next.clear();
        prev.clear();
        nextLine.invalidate();
        prevLine.invalidate();

        return token.token;
    }

    std::string sscanner::getNext() {
        if (!readForward) {
            curPos = tokenEnd;
        }

        if (!next.empty()) {
            std::string token = std::move(next.token);

            curPos = next.tokenEnd;
            tokenEnd = next.tokenEnd;
            tokenStart = next.tokenStart;

            next.clear();
            prev.clear();
            nextLine.invalidate();
            prevLine.invalidate();

            return token;
        }

        internal::Token token = findNext(curPos);
        curPos = token.tokenEnd;
        tokenEnd = token.tokenEnd;
        tokenStart = token.tokenStart;

        next.clear();
        prev.clear();
        nextLine.invalidate();
        prevLine.invalidate();

        return token.token;
    }

    std::string sscanner::getLast() {
        internal::Token token = findPrev(_size);

        curPos = token.tokenStart;
        tokenStart = token.tokenStart;
        tokenEnd = token.tokenEnd;

        next.clear();
        prev.clear();
        nextLine.invalidate();
        prevLine.invalidate();

        return token.token;
    }

    std::string sscanner::getPrev() {
        if (readForward) {
            curPos = tokenStart;
        }

        if (!prev.empty()) {
            std::string token = std::move(prev.token);

            curPos = prev.tokenStart;
            tokenStart = prev.tokenStart;
            tokenEnd = prev.tokenEnd;

            next.clear();
            prev.clear();
            nextLine.invalidate();
            prevLine.invalidate();

            return token;
        }

        internal::Token token = findPrev(curPos);
        curPos = token.tokenStart;
        tokenStart = token.tokenStart;
        tokenEnd = token.tokenEnd;

        next.clear();
        prev.clear();
        nextLine.invalidate();
        prevLine.invalidate();

        return token.token;
    }
}