#include "../../include/sscanner.hpp"

#include <cassert>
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

        // while (from >= 0 && std::iswspace(buffer[from])) {
        //     from--;
        // }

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


    // void sscanner::findNext(std::string& token, long long from) {
    //     curPos = from;

    //     while (curPos > 0 && !std::iswspace(buffer[curPos])) {
    //         curPos--;
    //     }

    //     while (curPos < _size && std::iswspace(buffer[curPos])) {
    //         curPos++;
    //     }

    //     tokenStart = curPos;

    //     while (!std::iswspace(buffer[curPos]) && curPos < _size) {
    //         token.push_back(buffer[curPos]);
    //         curPos++;
    //     }

    //     tokenEnd = curPos;
    //     readForward = true;
    // }

    // void sscanner::findPrev(std::string& token, long long from) {
    //     curPos = from;
    //     curPos--;

    //     while (std::iswspace(buffer[curPos]) && curPos > 0) {
    //         curPos--;
    //     }

    //     if (curPos <= 0) {
    //         curPos = 0;
    //         tokenStart = 0;
    //         tokenEnd = 0;
    //         return;
    //     }

    //     while (!std::iswspace(buffer[curPos]) && curPos > 0) {
    //         curPos--;
    //     }

    //     while (std::iswspace(buffer[curPos]) && curPos < _size) {
    //         curPos++;
    //     }

    //     tokenStart = curPos;

    //     while (!std::iswspace(buffer[curPos]) && curPos < _size) {
    //         token.push_back(buffer[curPos]);
    //         curPos++;
    //     }

    //     tokenEnd = curPos;
    //     curPos = tokenStart;
    //     readForward = false;
    // }
}