#include "../include/sscanner.hpp"

#include <iostream>

namespace scanpp {
    sscanner::sscanner(std::string_view view) : _size(view.size()), curPos(0), buffer(view) {
        std::cout << "view: " << view << std::endl;
    }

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
        std::cout << "buffer.size(): " << buffer.size() << std::endl;
        std::cout << "\"" << buffer << "\"" << std::endl;

        curPos = 0;
        std::string token = "";
        while (std::iswspace(buffer[curPos]) && curPos < _size) {
            std::cout << "incrementing: " << curPos << std::endl;
            curPos++;
        }

        while (!std::iswspace(buffer[curPos]) && curPos < _size) {
            token.push_back(buffer[curPos]);
            curPos++;
        }

        std::cout << "Returning: \"" << token << "\"" <<  std::endl;

        return token;
    }

    std::string sscanner::getNext() {
        if (curPos >= _size) {
            return "";
        }

        std::cout << "getNext: " << buffer[curPos] << std::endl;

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

        // while (!std::iswspace(buffer[curPos]) && curPos > 0) {
        //     token.
        // }

        return "";
    }
}