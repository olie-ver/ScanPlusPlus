#include "../include/sscanner.hpp"

#include <iostream>

namespace scanpp {
    sscanner::sscanner(std::string_view view) : tokenStart(0), tokenEnd(0), _size(view.size()), curPos(0), buffer(view) {}

    size_t sscanner::size() {
        return _size;
    }

    void sscanner::seekg(size_t pos) {
        curPos = std::clamp(pos, 0UL, _size);
    }

    size_t sscanner::tellg() {
        return curPos;
    }

    std::string sscanner::getFirst() {
        curPos = 0;
        std::string token = "";
        while (std::iswspace(buffer[curPos]) && curPos < _size) {
            curPos++;
        }

        tokenStart = curPos;

        while (!std::iswspace(buffer[curPos]) && curPos < _size) {
            token.push_back(buffer[curPos]);
            curPos++;
        }

        tokenEnd = curPos;

        // std::string_view view(buffer.begin() + tokenStart, buffer.begin() + tokenEnd);
        // std::cout << view << std::endl;

        readForward = true;

        return token;
    }

    std::string sscanner::getNext() {
        if (!readForward) {
            std::cout << "moving curPos\n";
            std::cout << "tokenEnd: " << tokenEnd << std::endl;
            curPos = tokenEnd;
        }

        std::cout << "curPos: " << curPos << std::endl;

        if (curPos >= _size) {
            curPos = _size;
            tokenStart = _size;
            tokenEnd = _size;
            return "";
        }

        std::string token = "";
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

        std::string_view view(buffer.begin() + tokenStart, buffer.begin() + tokenEnd);
        std::cout << view << std::endl;
        std::cout << "tokenStart: " << tokenStart << std::endl;
        std::cout << "tokenEnd: " << tokenEnd << std::endl;

        readForward = true;

        return token;
    }

    std::string sscanner::getLast() {
        curPos = _size - 1;
        std::string token = "";

        while (std::iswspace(buffer[curPos]) && curPos > 0) {
            curPos--;
        }

        while (!std::iswspace(buffer[curPos]) && curPos > 0) {
            curPos--;
        }

        if (std::iswspace(buffer[curPos]) && curPos < _size) {
            curPos++;
        }

        tokenStart = curPos;

        while (!std::iswspace(buffer[curPos]) && curPos < _size) {
            token.push_back(buffer[curPos]);
            curPos++;
        }

        tokenEnd = curPos;

        curPos = tokenStart;

        // std::string_view view(buffer.begin() + tokenStart, buffer.begin() + tokenEnd);
        // std::cout << view << std::endl;

        readForward = false;

        return token;
    }

    std::string sscanner::getPrev() {
        if (readForward) { //If we were last reading forward, need to move backwards one token
            curPos = tokenStart;
        }

        curPos -= 2;

        while (std::iswspace(buffer[curPos]) && curPos > 0) {
            curPos--;
        }

        if (curPos <= 0) {
            curPos = 0;
            tokenStart = 0;
            tokenEnd = 0;
            return "";
        }

        std::string token = "";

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

        return token;
    }
}