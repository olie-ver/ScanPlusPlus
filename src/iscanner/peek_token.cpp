#include "../../include/iscanner.hpp"

#include <iostream>

namespace scanpp {
    std::string iscanner::peekFirst() {
        internal::Token token = findNext(0);

        return token.token;
    }

    std::string iscanner::peekNext() {
        if (!next.empty()) {
            return next.token;
        }

        internal::Token token = findNext(curPos);
        next = std::move(token);
        return next.token;
    }

    std::string iscanner::peekLast() {
        internal::Token token = findPrev(buffer.size() - 2);
        return token.token;
    }

    std::string iscanner::peekPrev() {
        if (!prev.empty()) {
            return prev.token;
        }

        internal::Token token = findPrev(curPos);
        prev = std::move(token);
        return prev.token;
    }
}