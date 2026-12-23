#include "../../include/iscanner.hpp"

namespace scanpp {
    std::string iscanner::getNext() {
        internal::Token token;

        if (!next.empty()) {
            token = std::move(next);
        } else {
            if (!readForward) {
                curPos = tokenEnd;
            }

            token = findNext(curPos);
        }

        tokenStart = token.first;
        tokenEnd = token.last;
        curPos = token.last;

        next.clear();
        prev.clear();
        
        return token.token;
    }

    std::string iscanner::getPrev() {
        internal::Token token;

        if (!prev.empty()) {
            token = std::move(prev);
        } else {
            if (readForward) {
                curPos = tokenStart;
            }

            token = findPrev(curPos);
        }

        curPos = token.first;
        tokenStart = token.first;
        tokenEnd = token.last;

        next.clear();
        prev.clear();

        return token.token;
    }
}