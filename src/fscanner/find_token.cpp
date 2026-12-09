#include "../../include/fscanner.hpp"

#include <iostream>
#include <cassert>

namespace scanpp {
    internal::Token fscanner::findNext(long long pos) {
        internal::Token token;

        readForward = true;

        if (pos == _size) {
            return token;
        }

        long long bufferPos = pos - current.start;

        if (needsRead) {
            if (after.empty()) {
                file.clear();
                std::swap(before, current);
                size_t numBytes = std::min(static_cast<size_t>(_size - pos), BUFFERSIZE);
                current.resize(numBytes);
                file.seekg(curPos, std::ios::beg);
                file.read(current.data(), numBytes);
                current.start = curPos;
            } else {
                shiftBufferForwards();
            }
            bufferPos = 0;
            needsRead = false;
        }

        while (bufferPos >= 0 && !std::iswspace(current[bufferPos])) {
            bufferPos--;
            pos--;

            //accounts for needing to switch buffers while reading a ton of non-whitespace characters
            if (bufferPos <= 0 && pos != -1) { //need to shift buffers over
                shiftBufferBackwards();
                if (current.empty()) {
                    long long readFrom = std::clamp(static_cast<long long>(pos - BUFFERSIZE + 1), 
                        static_cast<long long>(0), static_cast<long long>(pos));

                    file.seekg(readFrom, std::ios::beg);

                    //If I'm swapping buffers and curPos < BUFFERSIZE, don't want to read BUFFERSIZE, want to read curPos + 1
                    size_t numBytes = std::min(static_cast<size_t>(pos + 1), std::min(_size - static_cast<size_t>(readFrom), BUFFERSIZE));
                    current.resize(numBytes);
                    file.read(current.data(), numBytes);
                    current.start = readFrom;
                }

                bufferPos = current.size() - 1;
            }
        }

        if (bufferPos == -1 && pos == -1) {
            bufferPos = 0;
            pos = 0;
        }

        while (bufferPos < current.size() && std::iswspace(current[bufferPos])) {
            bufferPos++;
            pos++;
        
            //accounts for needing to shift buffers while reading a ton of whitespace
            if (bufferPos == current.size() && pos < _size) { //need to shift buffers over
                shiftBufferForwards();

                //if the current buffer is empty, it needs to read
                if (current.empty()) {
                    size_t numBytes = std::min(static_cast<size_t>(_size - pos), BUFFERSIZE);
                    current.resize(numBytes);
                    file.read(current.data(), numBytes);
                    current.start = pos;
                }

                bufferPos = 0;
            }
        }

        token.tokenStart = pos;

        while (bufferPos < current.size() && !std::iswspace(current[bufferPos])) {
            token.push_back(current[bufferPos]);
            bufferPos++;
            pos++;

            //accounts for needing to switch buffers while reading a ton of non-whitespace characters
            if (bufferPos == current.size() && pos < _size) { //need to shift buffers over
                shiftBufferForwards();
                //if the current buffer is empty, it needs to read
                if (current.empty()) {
                    size_t numBytes = std::min(static_cast<size_t>(_size - pos), BUFFERSIZE);
                    current.resize(numBytes);
                    file.read(current.data(), numBytes);
                    current.start = pos;
                }

                bufferPos = 0;
            }
        }

        token.tokenEnd = pos;

        return token;
    }

    // internal::Token fscanner::findNext(long long pos) {
    //     internal::Token token;

    //     readForward = true;

    //     if (pos == _size) {
    //         return token;
    //     }

    //     long long bufferPos = curPos - current.start;

    //     if (needsRead) {
    //         if (after.empty()) {
    //             file.clear();
    //             std::swap(before, current);
    //             size_t numBytes = std::min(_size - curPos, BUFFERSIZE);
    //             current.resize(numBytes);
    //             file.seekg(curPos, std::ios::beg);
    //             file.read(current.data(), numBytes);
    //             current.start = curPos;
    //         } else {
    //             shiftBufferForwards();
    //         }
    //         bufferPos = 0;
    //         needsRead = false;
    //     }

    //     while (bufferPos >= 0 && !std::iswspace(current[bufferPos])) {
    //         bufferPos--;
    //         curPos--;

    //         //accounts for needing to switch buffers while reading a ton of non-whitespace characters
    //         if (bufferPos <= 0 && curPos != -1) { //need to shift buffers over
    //             shiftBufferBackwards();
    //             if (current.empty()) {
    //                 long long readFrom = std::clamp(static_cast<long long>(curPos - BUFFERSIZE + 1), 
    //                     static_cast<long long>(0), static_cast<long long>(curPos));

    //                 file.seekg(readFrom, std::ios::beg);

    //                 //If I'm swapping buffers and curPos < BUFFERSIZE, don't want to read BUFFERSIZE, want to read curPos + 1
    //                 size_t numBytes = std::min(curPos + 1, std::min(_size - static_cast<size_t>(readFrom), BUFFERSIZE));
    //                 current.resize(numBytes);
    //                 file.read(current.data(), numBytes);
    //                 current.start = readFrom;
    //             }

    //             bufferPos = current.size() - 1;
    //         }
    //     }

    //     if (bufferPos == -1 && curPos == -1) {
    //         bufferPos = 0;
    //         curPos = 0;
    //     }

    //     while (bufferPos < current.size() && std::iswspace(current[bufferPos])) {
    //         bufferPos++;
    //         curPos++;
        
    //         //accounts for needing to shift buffers while reading a ton of whitespace
    //         if (bufferPos == current.size() && curPos < _size) { //need to shift buffers over
    //             shiftBufferForwards();

    //             //if the current buffer is empty, it needs to read
    //             if (current.empty()) {
    //                 size_t numBytes = std::min(_size - curPos, BUFFERSIZE);
    //                 current.resize(numBytes);
    //                 file.read(current.data(), numBytes);
    //                 current.start = curPos;
    //             }

    //             bufferPos = 0;
    //         }
    //     }

    //     token.tokenStart = curPos;

    //     while (bufferPos < current.size() && !std::iswspace(current[bufferPos])) {
    //         token.push_back(current[bufferPos]);
    //         bufferPos++;
    //         curPos++;

    //         //accounts for needing to switch buffers while reading a ton of non-whitespace characters
    //         if (bufferPos == current.size() && curPos < _size) { //need to shift buffers over
    //             shiftBufferForwards();
    //             //if the current buffer is empty, it needs to read
    //             if (current.empty()) {
    //                 size_t numBytes = std::min(_size - curPos, BUFFERSIZE);
    //                 current.resize(numBytes);
    //                 file.read(current.data(), numBytes);
    //                 current.start = curPos;
    //             }

    //             bufferPos = 0;
    //         }
    //     }

    //     token.tokenEnd = curPos;

    //     return token;
    // }

    // internal::Token fscanner::findPrev(long long pos) {
    //     internal::Token token;

    //     readForward = false;

    //     if (pos <= 0) {
    //         return token;
    //     }

    //     long long bufferPos = curPos - current.start;

    //     if (needsRead) {
    //         if (before.empty()) {
    //             file.clear();
    //             std::swap(after, current);

    //             long long readFrom = std::clamp(static_cast<long long>(curPos - BUFFERSIZE + 1), 
    //                 static_cast<long long>(0), static_cast<long long>(curPos));

    //             file.seekg(readFrom, std::ios::beg);

    //             //If I'm swapping buffers and curPos < BUFFERSIZE, don't want to read BUFFERSIZE, want to read curPos + 1
    //             size_t numBytes = std::min(curPos + 1, std::min(_size - static_cast<size_t>(readFrom), BUFFERSIZE));
    //             current.resize(numBytes);
    //             file.read(current.data(), numBytes);
    //             current.start = readFrom;
    //         } else {
    //             shiftBufferBackwards();
    //         }
    //         bufferPos = current.size() - 1;
    //         needsRead = false;
    //     }

    //     // if (!std::iswspace(current[bufferPos])) {
    //     //     bufferPos--;
    //     //     curPos--;
    //     // } 

    //     while (bufferPos < current.size() && std::iswspace(current[bufferPos])) {
    //         bufferPos--;
    //         curPos--;
        
    //         //accounts for needing to shift buffers while reading a ton of whitespace
    //         if (bufferPos <= 0 && curPos != -1) {
    //             shiftBufferBackwards();
    //             if (current.empty()) {
    //                 long long readFrom = std::clamp(static_cast<long long>(curPos - BUFFERSIZE + 1), 
    //                     static_cast<long long>(0), static_cast<long long>(curPos));

    //                 file.seekg(readFrom, std::ios::beg);

    //                 //If I'm swapping buffers and curPos < BUFFERSIZE, don't want to read BUFFERSIZE, want to read curPos + 1
    //                 size_t numBytes = std::min(curPos + 1, std::min(_size - static_cast<size_t>(readFrom), BUFFERSIZE));
    //                 current.resize(numBytes);
    //                 file.read(current.data(), numBytes);
    //                 current.start = readFrom;
    //             }

    //             bufferPos = current.size() - 1;
    //         }
    //     }

    //     while (bufferPos >= 0 && !std::iswspace(current[bufferPos])) {
    //         bufferPos--;
    //         curPos--;

    //         //accounts for needing to switch buffers while reading a ton of non-whitespace characters
    //         if (bufferPos < 0 && curPos != -1) { //need to shift buffers over
    //             shiftBufferBackwards();
    //             if (current.empty()) {
    //                 long long readFrom = std::clamp(static_cast<long long>(curPos - BUFFERSIZE + 1), 
    //                     static_cast<long long>(0), static_cast<long long>(curPos));

    //                 file.seekg(readFrom, std::ios::beg);

    //                 //If I'm swapping buffers and curPos < BUFFERSIZE, don't want to read BUFFERSIZE, want to read curPos + 1
    //                 size_t numBytes = std::min(curPos, std::min(_size - static_cast<size_t>(readFrom), BUFFERSIZE));
    //                 current.resize(numBytes);
    //                 file.read(current.data(), numBytes);
    //                 current.start = readFrom;
    //             }

    //             bufferPos = current.size() - 1;
    //         }
    //     }

    //     if (bufferPos == -1 && curPos == -1) {
    //         bufferPos = 0;
    //         curPos = 0;
    //     }

    //     if (std::iswspace(current[bufferPos])) {
    //         bufferPos++;
    //         curPos++;
    //     }

    //     token.tokenStart = curPos;   
        
    //     while (bufferPos < current.size() && !std::iswspace(current[bufferPos])) {

    //         token.push_back(current[bufferPos]);
    //         bufferPos++;
    //         curPos++;

    //         //accounts for needing to switch buffers while reading a ton of non-whitespace characters
    //         if (bufferPos == current.size() && curPos < _size) { //need to shift buffers over
    //             shiftBufferForwards();
    //             //if the current buffer is empty, it needs to read
    //             if (current.empty()) {
    //                 // Do I need to seek to curPos and then read?
    //                 file.seekg(curPos, std::ios::beg);
    //                 size_t numBytes = std::min(_size - curPos, BUFFERSIZE);
    //                 current.resize(numBytes);
    //                 file.read(current.data(), numBytes);
    //                 current.start = curPos;
    //             }

    //             bufferPos = 0;
    //         }
    //     }

    //     token.tokenEnd = curPos;

    //     curPos = token.tokenStart;

    //     return token;
    // }
}