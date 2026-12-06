#include "../../include/fscanner.hpp"

#include <iostream>

namespace scanpp {
    std::string fscanner::getFirst() {
        std::cout << "CALLING GET FIRST" << std::endl;

        if (curPos > BUFFERSIZE) { //need to reread and clear buffers
            file.clear();
            file.seekg(0, std::ios::beg);
            
            size_t numBytes = std::min(_size, BUFFERSIZE);
            current.resize(numBytes);
            file.read(current.data(), numBytes);

            before.clear();
            after.clear();
        }
        
        curPos = 0;
        bufferPos = 0;

        std::string token;
        
        while (bufferPos < current.size() && std::iswspace(current[bufferPos])) {
            bufferPos++;
            curPos++;
        
            //accounts for needing to shift buffers while reading a ton of whitespace
            if (bufferPos == current.size() && curPos < _size) { //need to shift buffers over
                std::cout << "SWAPPING BUFFERS1" << std::endl;
                std::swap(before, current);
                std::swap(current, after);

                //if the current buffer is empty, it needs to read
                if (current.empty()) {
                    size_t numBytes = std::min(_size - curPos, BUFFERSIZE);
                    current.resize(numBytes);
                    file.read(current.data(), numBytes);

                    std::cout << "READING" << std::endl;
                    std::cout << "CURRENT BUFFER SIZE:" << current.size() << std::endl;
                }
                after.clear();
                bufferPos = 0;

                std::cout << "CURPOS: " << curPos << std::endl;
            }
        }

        tokenStart = curPos;

        while (bufferPos < current.size() && !std::iswspace(current[bufferPos])) {
            token.push_back(current[bufferPos]);
            bufferPos++;
            curPos++;

            //accounts for needing to switch buffers while reading a ton of non-whitespace characters
            if (bufferPos == current.size() && curPos < _size) { //need to shift buffers over
                std::cout << "SWAPPING BUFFERS2" << std::endl;
                std::swap(before, current);
                std::swap(current, after);
                //if the current buffer is empty, it needs to read
                if (current.empty()) {
                    size_t numBytes = std::min(_size - curPos, BUFFERSIZE);
                    current.resize(numBytes);
                    file.read(current.data(), numBytes);

                    std::cout << "READING" << std::endl;
                }
                after.clear();
                bufferPos = 0;
            }
        }

        tokenEnd = curPos;

        return token;
    }

    std::string fscanner::getNext() {
        std::cout << "CALLING GET NEXT" << std::endl;
        if (curPos == _size) {
            return "";
        }

        if (bufferPos == -1) {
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
            bufferPos = 0;
            curPos = 0;
        }

        std::cout << "CURPOS: " << curPos << std::endl;
        std::cout << "BUFFERPOS: " << bufferPos << std::endl;
        std::cout << "CURRENT BUFFER SIZE:" << current.size() << std::endl;

        std::string token;

        while (bufferPos > 0 && !std::iswspace(current[bufferPos])) {
            bufferPos--;
            curPos--;
        }

        while (bufferPos < current.size() && std::iswspace(current[bufferPos])) {
            bufferPos++;
            curPos++;
        
            //accounts for needing to shift buffers while reading a ton of whitespace
            if (bufferPos == current.size() && curPos < _size) { //need to shift buffers over
                std::cout << "SWAPPING BUFFERS1" << std::endl;
                std::swap(before, current);
                std::swap(current, after);

                //if the current buffer is empty, it needs to read
                if (current.empty()) {
                    size_t numBytes = std::min(_size - curPos, BUFFERSIZE);
                    current.resize(numBytes);
                    file.read(current.data(), numBytes);

                    std::cout << "READING" << std::endl;
                    std::cout << "CURRENT BUFFER SIZE:" << current.size() << std::endl;
                }
                after.clear();
                bufferPos = 0;

                std::cout << "CURPOS: " << curPos << std::endl;
            }
        }

        tokenStart = curPos;

        while (bufferPos < current.size() && !std::iswspace(current[bufferPos])) {
            token.push_back(current[bufferPos]);
            bufferPos++;
            curPos++;

            //accounts for needing to switch buffers while reading a ton of non-whitespace characters
            if (bufferPos == current.size() && curPos < _size) { //need to shift buffers over
                std::cout << "SWAPPING BUFFERS2" << std::endl;
                std::swap(before, current);
                std::swap(current, after);
                //if the current buffer is empty, it needs to read
                if (current.empty()) {
                    size_t numBytes = std::min(_size - curPos, BUFFERSIZE);
                    current.resize(numBytes);
                    file.read(current.data(), numBytes);

                    std::cout << "READING" << std::endl;
                }
                after.clear();
                bufferPos = 0;
            }
        }

        std::cout << "BEFORE BUFFER: \"" << before << "\"\n";
        std::cout << "CURRENT BUFFER: \"" << current << "\"\n";
        std::cout << "AFTER BUFFER: \"" << after << "\"\n";
        std::cout << "CURPOS: " << curPos << std::endl;
        std::cout << "BUFFERPOS: " << bufferPos << std::endl << std::endl;

        tokenEnd = curPos;

        return token;
    }

    std::string fscanner::getPrev() {
        
    }
}