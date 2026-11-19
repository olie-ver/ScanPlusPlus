#include "../../include/iscanner.hpp"

#include <limits>
#include <iostream>

namespace scanpp {
    std::string iscanner::getFirst() {
        std::string token;

        readForward = true;

        tokenStart = 0;
        curPos = 0;

        prev.clear();
        next.clear();
        
        while (curPos < buffer.size() && !std::iswspace(buffer[curPos])) {
            token.push_back(buffer[curPos]);
            curPos++;
        }

        // std::cout << "BUFFER: " << buffer << std::endl;

        tokenEnd = curPos;

        return token;
    }

    std::string iscanner::getNext() {
        std::string token;

        if (!next.empty()) {
            tokenStart = next.tokenStart;
            tokenEnd = next.tokenEnd;
            token = std::move(next.token);
            next.clear();
            prev.clear();

            readForward = true;

            curPos = next.tokenEnd;

            return token;
        }

        if (curPos < buffer.size()) {
            if (!readForward) {
                curPos = tokenEnd;
            }

            long long from = curPos;
            while (from > 0 && !std::iswspace(buffer[from])) {
                from--;
            }

            if (std::iswspace(buffer[from])) {
                from++;
            }

            tokenStart = from;

            while (from < buffer.size() && !std::iswspace(buffer[from])) {
                token.push_back(buffer[from]);
                from++;
            }

            // std::cout << "READ FROM BUFFER TOKEN END: " << from << std::endl;
            // std::cout << "CHAR AT BUFFER[TOKEN END]: \"" << buffer[from] << "\"" << std::endl;

            tokenEnd = from;
            curPos = from + 1;
        } else {
            stream.get() >> token;
            stream.get().clear();
            stream.get().ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            buffer.append(token);
            buffer.push_back('\n');

            tokenStart = curPos;

            while (tokenStart < buffer.size() && std::iswspace(buffer[tokenStart])) {
                tokenStart++;
            }

            tokenEnd = buffer.size();
            curPos = tokenEnd;
        }

        readForward = true;

        // std::cout << buffer << std::endl;
        // std::cout << "TOKEN START: " << tokenStart << std::endl;
        // std::cout << "TOKEN END: " << tokenEnd << std::endl;
        // std::cout << "TOKEN GOT: " << token << std::endl;

        next.clear();
        prev.clear();

        return token;
    }

    std::string iscanner::getPrev() {
        std::string token;

        if (!prev.empty()) {
            token = std::move(prev.token);
            tokenStart = prev.tokenStart;
            tokenEnd = prev.tokenEnd;
            curPos = prev.tokenStart;

            prev.clear();
            next.clear();

            readForward = false;

            return token;
        }

        if (readForward) {
            curPos = tokenStart;
        }

        long long from = curPos;

        if (from != 0) {
            from--;
        } else {
            curPos = 0;
            tokenStart = 0;
            tokenEnd = 0;

            readForward = false;
            return "";
        }

        while (from - 1 >= 0 && !std::iswspace(buffer[from - 1])) {
            from--;
        }

        tokenStart = from;
        curPos = from;

        while (from < buffer.size() && !std::iswspace(buffer[from])) {
            token.push_back(buffer[from]);
            from++;
        }

        tokenEnd = from;

        readForward = false;

        // std::cout << buffer << std::endl;

        // std::cout << "TOKEN START: " << tokenStart << std::endl;
        // std::cout << "TOKEN END: " << tokenEnd << std::endl;
        // std::cout << "TOKEN GOT: " << token << std::endl;

        next.clear();
        prev.clear();

        return token;
    }

    std::string iscanner::getLast() {
        std::string token;

        readForward = false;

        curPos = buffer.size() - 2;
        tokenEnd = buffer.size();

        prev.clear();
        next.clear();

        if (curPos <= 0) {
            return "";
        }

        while (curPos > 0 && !std::iswspace(buffer[curPos])) {
            curPos--;
        }

        if (std::iswspace(buffer[curPos])) {
            curPos++;
        }

        tokenStart = curPos;

        long long start = curPos;

        while (start < buffer.size() - 1) {
            token.push_back(buffer[start]);
            start++;
        }

        tokenEnd = buffer.size();

        return token;
    }
}