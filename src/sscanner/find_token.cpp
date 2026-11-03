#include "../../include/sscanner.hpp"

namespace scanpp {
    void sscanner::findNext(std::string& token, long long from) {
        curPos = from;

        while (curPos > 0 && !std::iswspace(buffer[curPos])) {
            curPos--;
        }

        while (curPos < _size && std::iswspace(buffer[curPos])) {
            curPos++;
        }

        tokenStart = curPos;

        while (!std::iswspace(buffer[curPos]) && curPos < _size) {
            token.push_back(buffer[curPos]);
            curPos++;
        }

        tokenEnd = curPos;
        readForward = true;
    }

    void sscanner::findPrev(std::string& token, long long from) {
        curPos = from;

        curPos -= 2;

        while (std::iswspace(buffer[curPos]) && curPos > 0) {
            curPos--;
        }

        if (curPos <= 0) {
            curPos = 0;
            tokenStart = 0;
            tokenEnd = 0;
            return;
        }

        while (!std::iswspace(buffer[curPos]) && curPos > 0) {
            curPos--;
        }

        while (std::iswspace(buffer[curPos]) && curPos < _size) {
            curPos++;
        }

        tokenStart = curPos;

        while (!std::iswspace(buffer[curPos]) && curPos < _size) {
            token.push_back(buffer[curPos]);
            curPos++;
        }

        tokenEnd = curPos;
        curPos = tokenStart;
        readForward = false;
    }
}