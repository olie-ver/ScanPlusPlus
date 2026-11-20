#include "../../include/iscanner.hpp"

#include <limits>
#include <iostream>

namespace scanpp {
    std::string iscanner::getFirst() {
        internal::Token token;

        int from = 0;

        if (buffer.empty()) {
            from = -1;
        }

        token = findNext(from);

        tokenStart = token.tokenStart;
        tokenEnd = token.tokenEnd;
        curPos = token.tokenEnd;

        prev.clear();
        next.clear();

        return token.token;

        // std::string token;

        // readForward = true;

        // tokenStart = 0;
        // curPos = 0;

        // prev.clear();
        // next.clear();
        
        // while (curPos < buffer.size() && !std::iswspace(buffer[curPos])) {
        //     token.push_back(buffer[curPos]);
        //     curPos++;
        // }

        // // std::cout << "BUFFER: " << buffer << std::endl;

        // tokenEnd = curPos;

        // return token;
    }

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

        tokenStart = token.tokenStart;
        tokenEnd = token.tokenEnd;
        curPos = token.tokenEnd;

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

        curPos = token.tokenStart;
        tokenStart = token.tokenStart;
        tokenEnd = token.tokenEnd;

        next.clear();
        prev.clear();

        return token.token;
    }

    std::string iscanner::getLast() {
        internal::Token token = findPrev(buffer.size() - 2);

        curPos = token.tokenStart;
        tokenStart = token.tokenStart;
        tokenEnd = token.tokenEnd;

        prev.clear();
        next.clear();

        return token.token;
    }
}