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
        readForward = true;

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
        readForward = true;

        return token;
    }

    bool sscanner::hasNext() {
        if (!readForward) {
            curPos = tokenEnd;
        }

        if (curPos >= _size) {
            curPos = _size;
            tokenStart = _size;
            tokenEnd = _size;
            return false;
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
        readForward = true;

        next = std::move(token);
        token.clear();
        
        return !next.empty();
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
        readForward = false;

        return token;
    }

    std::string sscanner::getPrev() {
        if (readForward) { //If we were last reading forward, need to move backwards one token
            curPos = tokenStart;
        }

        if (!prev.empty()) {
            std::string token = std::move(prev);
            prev.clear();
            return token;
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

    bool sscanner::hasPrev() {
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
            return false;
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

        prev = std::move(token);
        token.clear();

        return !prev.empty();
    }
}