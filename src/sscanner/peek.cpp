#include "../../include/sscanner.hpp"

namespace scanpp {
    std::string sscanner::peekFirst() {
        Token token = findNext(0);
        return token.token;
    }

    std::string sscanner::peekNext() {
        if (!next.empty()) {
            return next.token;
        }

        long long from = curPos;

        if (!readForward) {
            from = tokenEnd;
        }

        next = findNext(from);
        return next.token;
    }

    std::string sscanner::peekLast() {
        Token token = findPrev(_size - 1);
        return token.token;
    }
    
    std::string sscanner::peekPrev() {
        if (!prev.empty()) {
            return prev.token;
        }

        long long from = curPos;

        if (!readForward) {
            from = tokenStart;
        }

        prev = findPrev(from);
        return prev.token;
    }
}