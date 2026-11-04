#include "../../include/sscanner.hpp"

#include <iostream>

namespace scanpp {
    sscanner::Token sscanner::findNext(long long from) {
        Token token;
        readForward = true;

        if (from >= _size - 1) {
            token.tokenStart = from;
            token.tokenEnd = from;
            token.token = "";
            return token;
        }

        while (from > 0 && !std::iswspace(buffer[from])) {
            from--;
        }

        while (from < _size && std::iswspace(buffer[from])) {
            from++;
        }

        token.tokenStart = from;

        while (from < _size && !std::iswspace(buffer[from])) {
            token.token.push_back(buffer[from]);
            from++;
        }

        token.tokenEnd = from;
        return token;
    }

    sscanner::Token sscanner::findPrev(long long from) {
        Token token;
        readForward = false;

        from--;

        while (from > 0 && std::iswspace(buffer[from])) {
            from--;
        }

        if (from <= 0) {
            token.tokenStart = 0;
            token.tokenEnd = 0;
            token.token = "";
            return token;
        }

        while (from > 0 && !std::iswspace(buffer[from])) {
            from--;
        }

        while (from < _size && std::iswspace(buffer[from])) {
            from++;
        }

        token.tokenStart = from;

        while (from < _size && !std::iswspace(buffer[from])) {
            token.token.push_back(buffer[from]);
            from++;
        }

        token.tokenEnd = from;
        return token;
    }
}