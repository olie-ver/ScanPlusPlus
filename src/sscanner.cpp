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
        std::string token;
        findNext(token, 0);
        return token;
    }

    std::string sscanner::getNext() {
        if (!readForward) {
            curPos = tokenEnd;
        }

        if (!next.empty()) {
            std::string token = std::move(next);
            next.clear();
            return token;
        }

        if (curPos >= _size) {
            curPos = _size;
            tokenStart = _size;
            tokenEnd = _size;
            return "";
        }

        std::string token;
        findNext(token, curPos);
        return token;
    }

    bool sscanner::hasNext() {
        long long from = curPos;
        if (!readForward) {
            from = tokenEnd;
        }

        if (from >= _size) {
            curPos = _size;
            tokenStart = _size;
            tokenEnd = _size;
            return false;
        }

        std::string token;
        findNext(token, from);
        next = std::move(token);
        token.clear();
        return !next.empty();
    }

    std::string sscanner::getLast() {
        std::string token;
        findPrev(token, _size - 1);
        return token;
    }

    std::string sscanner::getPrev() {
        if (readForward) {
            curPos = tokenStart;
        }

        if (!prev.empty()) {
            std::string token = std::move(prev);
            prev.clear();
            return token;
        }

        if (curPos <= 0) {
            curPos = 0;
            tokenStart = 0;
            tokenEnd = 0;
            return "";
        }

        std::string token;
        findPrev(token, curPos);
        return token;
    }

    bool sscanner::hasPrev() {
        long long from = curPos;
        if (readForward) {
            from = tokenStart;
        }

        if (from <= 0) {
            curPos = 0;
            tokenStart = 0;
            tokenEnd = 0;
            return false;
        }

        std::string token;
        findNext(token, from);
        next = std::move(token);
        token.clear();
        return !next.empty();
    }
}