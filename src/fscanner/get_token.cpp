#include "../../include/fscanner.hpp"

#include <iostream>

namespace scanpp {
    std::string fscanner::getNext() {
        if (curPos == -1) {
            if (after.empty()) {
                std::swap(before, current);

                size_t numBytes = std::min(_size, BUFFERSIZE);
                current.resize(numBytes);
                file.read(current.data(), numBytes);
            } else {
                std::swap(before, current);
                std::swap(current, after);
                after.clear();
            }
            curPos = 0;
        }

        std::cout << "CURPOS: " << curPos << std::endl;

        std::string token;

        while (curPos > 0 && !std::iswspace(current[curPos])) {
            curPos--;
        }

        tokenStart = curPos;

        while (curPos < current.size() && std::iswspace(current[curPos])) {
            curPos++;
        }

        if (curPos == current.size()) { //need to shift buffers over
            std::cout << "SWAPPING BUFFERS1" << std::endl;
            std::swap(before, current);
            std::swap(current, after);
            //if the current buffer is empty, it needs to read
            after.clear();
            curPos = 0;
        }

        while (curPos < current.size() && !std::iswspace(current[curPos])) {
            token.push_back(current[curPos]);
            curPos++;
        }

        if (curPos == current.size()) { //need to shift buffers over
            std::cout << "SWAPPING BUFFERS2" << std::endl;
            std::swap(before, current);
            std::swap(current, after);
            //if the current buffer is empty, it needs to read
            after.clear();
            curPos = 0;
        }

        while (curPos < current.size() && !std::iswspace(current[curPos])) {
            token.push_back(current[curPos]);
            curPos++;
        }

        return token;
    }

    std::string fscanner::getPrev() {
        
    }
}