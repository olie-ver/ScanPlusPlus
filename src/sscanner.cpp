#include "../include/sscanner.hpp"

#include <iostream>

namespace scanpp {
    sscanner::sscanner(std::string_view view) : tokenStart(0), tokenEnd(0), _size(view.size()), curPos(0), buffer(view) {}

    size_t sscanner::size() {
        return _size;
    }

    void sscanner::seekg(long long pos) {
        curPos = std::clamp(pos, 0LL, static_cast<long long>(_size));
        tokenStart = curPos;
        tokenEnd = curPos;

        next.clear();
        prev.clear();
    }

    size_t sscanner::tellg() {
        return curPos;
    }

    std::string sscanner::getFirst() {
        Token token = findNext(0);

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

        Token token = findNext(curPos);
        curPos = token.tokenEnd;
        tokenEnd = token.tokenEnd;
        tokenStart = token.tokenStart;

        prev.clear();
        return token.token;
    }

    bool sscanner::hasNext() {
        long long from = curPos;
        if (!readForward) {
            from = tokenEnd;
        }

        if (from >= _size) {
            next.clear();
            return false;
        }

        next = findNext(from);
        curPos = from;
        return !next.empty();
    }

    std::string sscanner::getLast() {
        Token token = findPrev(_size - 1);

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

        Token token = findPrev(curPos);
        curPos = token.tokenStart;
        tokenStart = token.tokenStart;
        tokenEnd = token.tokenEnd;

        next.clear();
        return token.token;
    }

    bool sscanner::hasPrev() {
        long long from = curPos;
        if (readForward) {
            from = tokenStart;
        }

        if (from <= 0) {
            return false;
        }

        prev = findPrev(from);
        curPos = from;
        return !prev.empty();
    }
}