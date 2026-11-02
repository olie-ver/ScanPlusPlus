#include "../include/sscanner.hpp"

#include <iostream>

namespace scanpp {
    sscanner::sscanner(std::string_view view) : _size(view.size()), curPos(0), buffer(view) {}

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

        while (!std::iswspace(buffer[curPos]) && curPos < _size) {
            token.push_back(buffer[curPos]);
            curPos++;
        }

        return token;
    }

    std::string sscanner::getNext() {
        if (curPos >= _size) {
            return "";
        }

        std::string token = "";
        while (!std::iswspace(buffer[curPos]) && curPos > 0) {
            curPos--;
        }

        while (std::iswspace(buffer[curPos])) {
            curPos++;
        }

        while (!std::iswspace(buffer[curPos]) && curPos < _size) {
            token.push_back(buffer[curPos]);
            curPos++;
        }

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

        if (std::iswspace(buffer[curPos])) {
            curPos++;
        }

        size_t prevPos = curPos;

        while (!std::iswspace(buffer[curPos]) && curPos < _size) {
            token.push_back(buffer[curPos]);
            curPos++;
        }

        curPos = prevPos;

        return token;
    }

    std::string sscanner::getPrev() {
        curPos -= 2;

        while (std::iswspace(buffer[curPos]) && curPos > 0) {
            curPos--;
        }

        if (curPos <= 0) {
            return "";
        }

        std::string token = "";

        while (!std::iswspace(buffer[curPos]) && curPos > 0) {
            curPos--;
        }

        while (std::iswspace(buffer[curPos])) {
            curPos++;
        }

        size_t prevPos = curPos;

        while (!std::iswspace(buffer[curPos]) && curPos < _size) {
            token.push_back(buffer[curPos]);
            curPos++;
        }

        curPos = prevPos;

        return token;
    }
}