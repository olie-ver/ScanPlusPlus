#include "../../include/fscanner.hpp"

#include <iostream>

namespace scanpp {
    internal::Token fscanner::findNext(long long pos) {
        if (!readForward) {
            // adjust curPos and bufferPos later
        }

        internal::Token token;

        readForward = true;

        std::cout << "CALLING GET NEXT" << std::endl;
        if (pos == _size) {
            return token;
        }

        long long bufferPos = curPos - current.start;

        std::cout << "INITIAL CURPOS: " << curPos << std::endl;
        std::cout << "INITIAL BUFFERPOS: " << bufferPos << std::endl << std::endl;

        if (needsRead) {
            std::cout << "NEEDS READ" << std::endl;
            if (after.empty()) {
                // std::cout << "AFTER IS EMPTY" << std::endl;

                file.clear();
                std::swap(before, current);
                size_t numBytes = std::min(_size, BUFFERSIZE);
                current.resize(numBytes);
                file.seekg(curPos, std::ios::beg);
                file.read(current.data(), numBytes);
                current.start = curPos;

                std::cout << "CURRENT.START: " << current.start << std::endl;
            } else {
                shiftBufferForwards();
            }
            bufferPos = 0;
            needsRead = false;

            std::cout << std::endl;
        }

        std::cout << "CURPOS: " << curPos << std::endl;
        std::cout << "BUFFERPOS: " << bufferPos << std::endl;
        std::cout << "CURRENT BUFFER SIZE: " << current.size() << std::endl << std::endl;

        while (bufferPos >= 0 && !std::iswspace(current[bufferPos])) {
            bufferPos--;
            curPos--;

            // std::cout << "BUFFERPOS2: " << bufferPos << std::endl;
            // std::cout << "CURPOS2: " << curPos << std::endl;

            //accounts for needing to switch buffers while reading a ton of non-whitespace characters
            if (bufferPos <= 0 && curPos != -1) { //need to shift buffers over
                shiftBufferBackwards();
                // std::cout << "BUFFERPOS3: " << bufferPos << std::endl;
                // std::cout << "CURPOS3: " << curPos << std::endl;
                //if the current buffer is empty, it needs to read
                if (current.empty()) {
                    long long readFrom = std::clamp(static_cast<long long>(curPos - BUFFERSIZE + 1), 
                        static_cast<long long>(0), static_cast<long long>(curPos)); //either _size or curPos, don't know which one yet

                    // std::cout << "READING FROM POSITION: " << readFrom << std::endl;

                    file.seekg(readFrom, std::ios::beg);

                    //If I'm swapping buffers and curPos < BUFFERSIZE, don't want to read BUFFERSIZE, want to read curPos + 1
                    size_t numBytes = std::min(curPos + 1, std::min(_size - static_cast<size_t>(readFrom), BUFFERSIZE));
                    current.resize(numBytes);
                    file.read(current.data(), numBytes);
                    current.start = readFrom;

                    std::cout << "CURRENT.START: " << current.start << std::endl;

                    // std::cout << "READING" << std::endl;
                }
                bufferPos = current.size() - 1;

                // std::cout << "BUFFERPOS AFTER READING: " << bufferPos << std::endl;
            }
        }

        // std::cout << std::endl;

        if (bufferPos == -1 && curPos == -1) {
            // std::cout << "BUFFER TOO FAR BACK" << std::endl << std::endl;
            bufferPos = 0;
            curPos = 0;
        }

        // std::cout << "BUFFERPOS4: " << bufferPos << std::endl;
        // std::cout << "CURPOS4: " << curPos << std::endl << std::endl;

        while (bufferPos < current.size() && std::iswspace(current[bufferPos])) {
            bufferPos++;
            curPos++;
        
            //accounts for needing to shift buffers while reading a ton of whitespace
            if (bufferPos == current.size() && curPos < _size) { //need to shift buffers over
                shiftBufferForwards();

                //if the current buffer is empty, it needs to read
                if (current.empty()) {
                    size_t numBytes = std::min(_size - curPos, BUFFERSIZE);
                    current.resize(numBytes);
                    file.read(current.data(), numBytes);

                    // std::cout << "READING2" << std::endl;
                    // std::cout << "CURRENT BUFFER SIZE2:" << current.size() << std::endl;
                    current.start = curPos;

                    std::cout << "CURRENT.START: " << current.start << std::endl;
                }
                bufferPos = 0;

                // std::cout << "CURPOS5: " << curPos << std::endl;
            }
        }

        // std::cout << std::endl;

        token.tokenStart = curPos;

        // std::cout << "FOUND TOKEN START AT (CURPOS): " << curPos << std::endl;
        // std::cout << "FOUND TOKEN START AT (BUFFERPOS): " << bufferPos << std::endl;

        while (bufferPos < current.size() && !std::iswspace(current[bufferPos])) {
            // std::cout << "PUSHING BACK: \"" << current[bufferPos] << "\"" << std::endl;
            token.push_back(current[bufferPos]);
            bufferPos++;
            curPos++;

            //accounts for needing to switch buffers while reading a ton of non-whitespace characters
            if (bufferPos == current.size() && curPos < _size) { //need to shift buffers over
                shiftBufferForwards();
                //if the current buffer is empty, it needs to read
                if (current.empty()) {
                    size_t numBytes = std::min(_size - curPos, BUFFERSIZE);
                    current.resize(numBytes);
                    file.read(current.data(), numBytes);
                    current.start = curPos;

                    std::cout << "CURRENT.START: " << current.start << std::endl;

                    // std::cout << "READING3" << std::endl;

                    // std::cout << "CURRENT SIZE: " << current.size() << std::endl;
                    // std::cout << "\"" << current << "\"" << std::endl;
                }
                bufferPos = 0;

            }
        }

        token.tokenEnd = curPos;

        // std::cout << "TOKEN LENGTH: " << token.token.size() << std::endl;

        return token;
    }
}