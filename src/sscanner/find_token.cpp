#include "../../include/sscanner.hpp"

#include <iostream>

namespace scanpp {
    scanpp::internal::Token sscanner::findNext(size_t from) {
        internal::Token token;
        readForward = true;

        if (from == -1 || !std::iswspace(buffer[from])) {
            from++;
        }

        if (from > _size - 1) {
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

        token.tokenEnd = from - 1;
        return token;
    }

    scanpp::internal::Token sscanner::findPrev(size_t from) {
        internal::Token token;
        readForward = false;

        if (from == 0) {
            token.tokenStart = from;
            token.tokenEnd = from;
            token.token = "";
            return token;
        }

        from--;

        while (from >= 0 && std::iswspace(buffer[from])) {
            from--;
        }

        if (from < 0) {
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

        token.tokenEnd = from - 1;
        return token;
    }
}