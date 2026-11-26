#include "../../include/iscanner.hpp"

namespace scanpp {
    std::string iscanner::peekFirst() {
        if (buffer.empty()) {
            return "";
        }

        internal::Token token = findNext(0);

        return token.token;
    }

    std::string iscanner::peekNext() {
        if (!next.empty()) {
            return next.token;
        }

        size_t from = curPos;

        if (!readForward) {
            from = tokenEnd;
        }

        internal::Token token = findNext(from);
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

        size_t from = curPos;

        if (readForward) {
            from = tokenStart;
        }

        if (from == buffer.size()) {
            from -= 2;
        }

        internal::Token token = findPrev(from);
        prev = std::move(token);
        return prev.token;
    }
}