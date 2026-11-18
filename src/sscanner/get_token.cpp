#include "../../include/sscanner.hpp"

namespace scanpp {
    std::string sscanner::getFirst() {
        internal::Token token = findNext(0);

        curPos = token.tokenEnd;
        tokenEnd = token.tokenEnd;
        tokenStart = token.tokenStart;

        return token.token;
    }

    std::string sscanner::getNext() {
        if (!readForward) {
            curPos = tokenEnd;
        }

        if (!next.empty()) {
            std::string token = std::move(next.token);
            next.clear();
            prev.clear();

            curPos = next.tokenEnd;
            tokenEnd = next.tokenEnd;
            tokenStart = next.tokenStart;

            return token;
        }

        internal::Token token = findNext(curPos);
        curPos = token.tokenEnd;
        tokenEnd = token.tokenEnd;
        tokenStart = token.tokenStart;

        next.clear();
        prev.clear();
        return token.token;
    }

    std::string sscanner::getLast() {
        internal::Token token = findPrev(_size);

        curPos = token.tokenStart;
        tokenStart = token.tokenStart;
        tokenEnd = token.tokenEnd;

        return token.token;
    }

    std::string sscanner::getPrev() {
        if (readForward) {
            curPos = tokenStart;
        }

        if (!prev.empty()) {
            std::string token = std::move(prev.token);
            prev.clear();
            next.clear();

            curPos = prev.tokenStart;
            tokenStart = prev.tokenStart;
            tokenEnd = prev.tokenEnd;

            return token;
        }

        internal::Token token = findPrev(curPos);
        curPos = token.tokenStart;
        tokenStart = token.tokenStart;
        tokenEnd = token.tokenEnd;

        prev.clear();
        next.clear();
        return token.token;
    }
}