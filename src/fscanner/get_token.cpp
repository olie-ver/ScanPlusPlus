#include "../../include/fscanner.hpp"

#include <iostream>

namespace scanpp {
    std::string fscanner::getFirst() {
        curPos = 0;
        internal::Token token = findNext(curPos);
        tokenStart = token.tokenStart;
        tokenEnd = token.tokenEnd;
        return token.token;
    }

    std::string fscanner::getNext() {
        internal::Token token = findNext(curPos);
        tokenStart = token.tokenStart;
        tokenEnd = token.tokenEnd;
        return token.token;
    }
    // std::string fscanner::getFirst() {
    //     std::cout << "CALLING GET FIRST" << std::endl;

    //     if (curPos > BUFFERSIZE || bufferPos == -1) { //need to reread and clear buffers
    //         //Can I use what I did in seekg to make sure that I can prevent an unnecessary read?
    //         file.clear();
    //         file.seekg(0, std::ios::beg);
            
    //         size_t numBytes = std::min(_size, BUFFERSIZE);
    //         current.resize(numBytes);
    //         file.read(current.data(), numBytes);

    //         before.clear();
    //         after.clear();
    //     }
        
    //     curPos = 0;
    //     bufferPos = 0;

    //     std::string token;
        
    //     while (bufferPos < current.size() && std::iswspace(current[bufferPos])) {
    //         bufferPos++;
    //         curPos++;
        
    //         //accounts for needing to shift buffers while reading a ton of whitespace
    //         if (bufferPos == current.size() && curPos < _size) { //need to shift buffers over
    //             std::cout << "SWAPPING BUFFERS1" << std::endl;
    //             std::swap(before, current);
    //             std::swap(current, after);

    //             //if the current buffer is empty, it needs to read
    //             if (current.empty()) {
    //                 size_t numBytes = std::min(_size - curPos, BUFFERSIZE);
    //                 current.resize(numBytes);
    //                 file.read(current.data(), numBytes);

    //                 std::cout << "READING" << std::endl;
    //                 std::cout << "CURRENT BUFFER SIZE:" << current.size() << std::endl;
    //             }
    //             after.clear();
    //             bufferPos = 0;

    //             std::cout << "CURPOS: " << curPos << std::endl;
    //         }
    //     }

    //     tokenStart = curPos;

    //     while (bufferPos < current.size() && !std::iswspace(current[bufferPos])) {
    //         token.push_back(current[bufferPos]);
    //         bufferPos++;
    //         curPos++;

    //         //accounts for needing to switch buffers while reading a ton of non-whitespace characters
    //         if (bufferPos == current.size() && curPos < _size) { //need to shift buffers over
    //             // std::cout << "SWAPPING BUFFERS2" << std::endl;
    //             std::swap(before, current);
    //             std::swap(current, after);
    //             //if the current buffer is empty, it needs to read
    //             if (current.empty()) {
    //                 size_t numBytes = std::min(_size - curPos, BUFFERSIZE);
    //                 current.resize(numBytes);
    //                 file.read(current.data(), numBytes);

    //                 std::cout << "READING" << std::endl;
    //             }
    //             after.clear();
    //             bufferPos = 0;
    //         }
    //     }

    //     tokenEnd = curPos;

    //     return token;
    // }

    // std::string fscanner::getNext() {
    //     // std::cout << "CALLING GET NEXT" << std::endl;
    //     if (curPos == _size) {
    //         return "";
    //     }

    //     std::cout << "CURPOS: " << curPos << std::endl;
    //     std::cout << "BUFFERPOS: " << bufferPos << std::endl;

    //     if (bufferPos == -1) {
    //         if (after.empty()) {
    //             std::swap(before, current);

    //             size_t numBytes = std::min(_size, BUFFERSIZE);
    //             current.resize(numBytes);
    //             file.read(current.data(), numBytes);

    //             std::cout << "READING FROM FILE" << std::endl;
    //         } else {
    //             std::swap(before, current);
    //             std::swap(current, after);
    //             after.clear();
    //         }
    //         bufferPos = 0;
    //     }

    //     // std::cout << "CURPOS: " << curPos << std::endl;
    //     // std::cout << "BUFFERPOS: " << bufferPos << std::endl;
    //     // std::cout << "CURRENT BUFFER SIZE:" << current.size() << std::endl;

    //     std::string token;

    //     while (bufferPos >= 0 && !std::iswspace(current[bufferPos])) {
    //         bufferPos--;
    //         curPos--;

    //         std::cout << "BUFFERPOS2: " << bufferPos << std::endl;
    //         std::cout << "CURPOS2: " << curPos << std::endl;

    //         //accounts for needing to switch buffers while reading a ton of non-whitespace characters
    //         if (bufferPos <= 0 && curPos != -1) { //need to shift buffers over
    //             std::cout << "SWAPPING BUFFERS3" << std::endl;
    //             std::cout << "BUFFERPOS: " << bufferPos << std::endl;
    //             std::cout << "CURPOS: " << curPos << std::endl;

    //             std::swap(before, current);
    //             std::swap(before, after);
    //             //if the current buffer is empty, it needs to read
    //             if (current.empty()) {
    //                 long long readFrom = std::clamp(static_cast<long long>(curPos - BUFFERSIZE + 1), 
    //                     static_cast<long long>(0), static_cast<long long>(curPos)); //either _size or curPos, don't know which one yet

    //                 std::cout << "READING FROM POSITION: " << readFrom << std::endl;

    //                 file.seekg(readFrom, std::ios::beg);

    //                 //If I'm swapping buffers and curPos < BUFFERSIZE, don't want to read BUFFERSIZE, want to read curPos + 1
    //                 size_t numBytes = std::min(curPos + 1, std::min(_size - static_cast<size_t>(readFrom), BUFFERSIZE));
    //                 current.resize(numBytes);
    //                 file.read(current.data(), numBytes);

    //                 std::cout << "READING" << std::endl;
    //                 std::cout << current << std::endl;
    //             }
    //             before.clear();
    //             bufferPos = current.size() - 1;

    //             std::cout << "BUFFERPOS AFTER READING: " << bufferPos << std::endl;
    //         }
    //     }

    //     if (bufferPos == -1 && curPos == -1) {
    //         bufferPos = 0;
    //         curPos = 0;
    //     }

    //     std::cout << "BUFFERPOS4: " << bufferPos << std::endl;
    //     std::cout << "CURPOS4: " << curPos << std::endl;

    //     while (bufferPos < current.size() && std::iswspace(current[bufferPos])) {
    //         bufferPos++;
    //         curPos++;
        
    //         //accounts for needing to shift buffers while reading a ton of whitespace
    //         if (bufferPos == current.size() && curPos < _size) { //need to shift buffers over
    //             // std::cout << "SWAPPING BUFFERS1" << std::endl;
    //             std::swap(before, current);
    //             std::swap(current, after);

    //             //if the current buffer is empty, it needs to read
    //             if (current.empty()) {
    //                 size_t numBytes = std::min(_size - curPos, BUFFERSIZE);
    //                 current.resize(numBytes);
    //                 file.read(current.data(), numBytes);

    //                 // std::cout << "READING" << std::endl;
    //                 // std::cout << "CURRENT BUFFER SIZE:" << current.size() << std::endl;
    //             }
    //             after.clear();
    //             bufferPos = 0;

    //             // std::cout << "CURPOS: " << curPos << std::endl;
    //         }
    //     }

    //     tokenStart = curPos;

    //     while (bufferPos < current.size() && !std::iswspace(current[bufferPos])) {
    //         token.push_back(current[bufferPos]);
    //         bufferPos++;
    //         curPos++;

    //         //accounts for needing to switch buffers while reading a ton of non-whitespace characters
    //         if (bufferPos == current.size() && curPos < _size) { //need to shift buffers over
    //             // std::cout << "SWAPPING BUFFERS2" << std::endl;
    //             std::swap(before, current);
    //             std::swap(current, after);
    //             //if the current buffer is empty, it needs to read
    //             if (current.empty()) {
    //                 size_t numBytes = std::min(_size - curPos, BUFFERSIZE);
    //                 current.resize(numBytes);
    //                 file.read(current.data(), numBytes);

    //                 // std::cout << "READING" << std::endl;
    //             }
    //             after.clear();
    //             bufferPos = 0;
    //         }
    //     }

    //     // std::cout << "BEFORE BUFFER: \"" << before << "\"\n";
    //     // std::cout << "CURRENT BUFFER: \"" << current << "\"\n";
    //     // std::cout << "AFTER BUFFER: \"" << after << "\"\n";
    //     // std::cout << "CURPOS: " << curPos << std::endl;
    //     // std::cout << "BUFFERPOS: " << bufferPos << std::endl << std::endl;

    //     tokenEnd = curPos;

    //     return token;
    // }

    // std::string fscanner::getPrev() {
    //     std::cout << "CALLING GETPREV" << std::endl;
    //     if (curPos <= 0) {
    //         std::cout << "CURPOS: " << curPos << std::endl;
    //         return "";
    //     }

    //     std::cout << "CURPOS: " << curPos << std::endl;
    //     std::cout << "BUFFERPOS: " << bufferPos << std::endl;

    //     if (bufferPos == -1) {
    //         if (before.empty()) {
    //             std::swap(after, current);

    //             size_t numBytes = std::min(curPos, BUFFERSIZE);
    //             current.resize(numBytes);

    //             file.seekg(-numBytes, std::ios::cur);

    //             file.read(current.data(), numBytes);

    //             std::cout << "READING FROM FILE" << std::endl;
    //         } else {
    //             std::swap(before, current);
    //             std::swap(before, after);
    //             before.clear();
    //         }
    //         bufferPos = current.size() - 1;
    //     }

    //     // Want to think about when I'm getting the last token and there's more than a buffer's worth of space between it and the previous token
    //     while (bufferPos >= 0 && std::iswspace(current[bufferPos])) {
    //         bufferPos--;
    //         // curPos--;

    //         if (bufferPos <= 0 && curPos != 0) {
    //             std::cout << "SWAPPING BUFFERS8" << std::endl;
    //             std::swap(before, current);
    //             std::swap(before, after);
    //             //if the current buffer is empty, it needs to read
    //             if (current.empty()) {
    //                 size_t numBytes = std::min(_size, BUFFERSIZE);
    //                 current.resize(numBytes);
    //                 file.seekg(-numBytes, std::ios::cur);
    //                 file.read(current.data(), numBytes);

    //                 std::cout << "READING" << std::endl;
    //                 std::cout << current << std::endl;
    //             }
    //             before.clear();
    //             bufferPos = current.size() - 1;
    //         }

    //         curPos--;
    //     }

    //     std::cout << "CURPOS8: " << curPos << std::endl;
    //     std::cout << "BUFFERPOS8: " << bufferPos << std::endl;

    //     // Want to think about when I'm getting the previous token and it's in the middle of a token, or that token is very long to get the beginning of
    //     while (bufferPos >= 0 && !std::iswspace(current[bufferPos])) {
    //         bufferPos--;

    //         if (bufferPos <= 0 && curPos - 1 != 0 && curPos - 1 != -1) {
    //             std::cout << "SWAPPING BUFFERS2" << std::endl;
    //             std::swap(before, current);
    //             std::swap(before, after);
    //             //if the current buffer is empty, it needs to read
    //             if (current.empty()) {
    //                 size_t numBytes = std::min(curPos, BUFFERSIZE);
    //                 current.resize(numBytes);
    //                 file.seekg(-numBytes, std::ios::cur);
    //                 file.read(current.data(), numBytes);

    //                 std::cout << "READING" << std::endl;
    //             }
    //             before.clear();
    //             bufferPos = current.size() - 1;
    //         }
    //         curPos--;

    //         std::cout << "CURPOS6: " << curPos << std::endl;
    //         std::cout << "BUFFERPOS6: " << bufferPos << std::endl;
    //     }

    //     std::cout << "CURPOS5: " << curPos << std::endl;
    //     std::cout << "BUFFERPOS5: " << bufferPos << std::endl;

    //     if (bufferPos == -1 && curPos == -1) {
    //         bufferPos = 0;
    //         curPos = 0;
    //     }

    //     if (std::iswspace(current[bufferPos])) {
    //         curPos++;
    //         bufferPos++;
    //     }

    //     tokenStart = curPos;
    //     bufStartPos = bufferPos;

    //     std::cout << "READING FROM: " << curPos << std::endl;
    //     std::cout << "READING FROM: " << bufferPos << std::endl;

    //     std::string token;

    //     // Want to think about when I'm reading the previous token and it's very long to read the entirety
    //     while (bufferPos < current.size() && !std::iswspace(current[bufferPos])) {
    //         std::cout << "PUSHING BACK CHAR" << std::endl;
    //         token.push_back(current[bufferPos]);
    //         bufferPos++;
    //         curPos++;

    //         //accounts for needing to switch buffers while reading a ton of non-whitespace characters
    //         if (bufferPos == current.size() && curPos < _size) { //need to shift buffers over
    //             // std::cout << "SWAPPING BUFFERS2" << std::endl;
    //             std::swap(before, current);
    //             std::swap(current, after);
    //             //if the current buffer is empty, it needs to read
    //             if (current.empty()) {
    //                 size_t numBytes = std::min(_size - curPos, BUFFERSIZE);
    //                 current.resize(numBytes);
    //                 file.read(current.data(), numBytes);

    //                 // std::cout << "READING" << std::endl;
    //             }
    //             after.clear();
    //             bufferPos = 0;
    //         }
    //     }

    //     tokenEnd = curPos;

    //     curPos = tokenStart - 1; //restore curPos to the beginning of the token because we're reading backwards
    //     bufferPos = bufStartPos - 1;

    //     return token;
    // }

    // std::string fscanner::getLast() {
    //     std::cout << "CALLING GET LAST" << std::endl;

    //     if (curPos > BUFFERSIZE || bufferPos == -1) { //need to reread and clear buffers
    //         //Can I use what I did in seekg to make sure that I can prevent an unnecessary read?
    //         file.clear();
            
    //         size_t numBytes = std::min(_size, BUFFERSIZE);
    //         current.resize(numBytes);

    //         std::cout << "READING " << numBytes << " BYTES " << std::endl;

    //         file.seekg(-numBytes, std::ios::end);
    //         file.read(current.data(), numBytes);

    //         std::cout << current << std::endl;

    //         before.clear();
    //         after.clear();
    //     }

    //     curPos = _size - 1;
    //     bufferPos = current.size() - 1;

    //     std::cout << "BUFFERPOS1: " << bufferPos << std::endl;
    //     std::cout << "CURPOS1: " << curPos << std::endl;

    //     while (bufferPos >= 0 && !std::iswspace(current[bufferPos])) {
    //         bufferPos--;
    //         curPos--;

    //         std::cout << "BUFFERPOS2: " << bufferPos << std::endl;
    //         std::cout << "CURPOS2: " << curPos << std::endl;

    //         //accounts for needing to switch buffers while reading a ton of non-whitespace characters
    //         if (bufferPos <= 0 && curPos != -1) { //need to shift buffers over
    //             std::cout << "SWAPPING BUFFERS3" << std::endl;
    //             std::cout << "BUFFERPOS: " << bufferPos << std::endl;
    //             std::cout << "CURPOS: " << curPos << std::endl;

    //             std::swap(before, current);
    //             std::swap(before, after);
    //             //if the current buffer is empty, it needs to read
    //             if (current.empty()) {
    //                 long long readFrom = std::clamp(static_cast<long long>(curPos - BUFFERSIZE + 1), 
    //                     static_cast<long long>(0), static_cast<long long>(curPos)); //either _size or curPos, don't know which one yet

    //                 std::cout << "READING FROM POSITION: " << readFrom << std::endl;

    //                 file.seekg(readFrom, std::ios::beg);

    //                 //If I'm swapping buffers and curPos < BUFFERSIZE, don't want to read BUFFERSIZE, want to read curPos + 1
    //                 size_t numBytes = std::min(curPos + 1, std::min(_size - static_cast<size_t>(readFrom), BUFFERSIZE));
    //                 current.resize(numBytes);
    //                 file.read(current.data(), numBytes);

    //                 std::cout << "READING" << std::endl;
    //                 std::cout << current << std::endl;
    //             }
    //             before.clear();
    //             bufferPos = current.size() - 1;

    //             std::cout << "BUFFERPOS AFTER READING: " << bufferPos << std::endl;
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

    //     std::string token;

    //     std::cout << "BUFFERPOS4: " << bufferPos << std::endl;
    //     std::cout << "CURPOS4: " << curPos << std::endl;

    //     tokenStart = curPos;
    //     bufStartPos = bufferPos;

    //     while (bufferPos < current.size() && !std::iswspace(current[bufferPos])) {
    //         token.push_back(current[bufferPos]);
    //         bufferPos++;
    //         curPos++;

    //         //accounts for needing to switch buffers while reading a ton of non-whitespace characters
    //         if (bufferPos == current.size() && curPos < _size) { //need to shift buffers over
    //             // std::cout << "SWAPPING BUFFERS2" << std::endl;
    //             std::swap(before, current);
    //             std::swap(current, after);
    //             //if the current buffer is empty, it needs to read
    //             if (current.empty()) {
    //                 size_t numBytes = std::min(_size - curPos, BUFFERSIZE);
    //                 current.resize(numBytes);
    //                 file.read(current.data(), numBytes);

    //                 // std::cout << "READING" << std::endl;
    //             }
    //             after.clear();
    //             bufferPos = 0;
    //         }
    //     }

    //     tokenEnd = curPos;
    //     bufStartEnd = bufferPos;

    //     std::cout << "RESTORING CURPOS TO: " << tokenStart - 1 << std::endl;
    //     std::cout << "RESTORING BUFFERPOS TO: " << bufStartPos - 1 << std::endl;

    //     curPos = tokenStart - 1; //restore curPos to the beginning of the token because we're reading backwards
    //     bufferPos = bufStartPos - 1;

    //     return token;
    // }
}