#include "../../include/iscanner.hpp"

#include <iostream>

namespace scanpp {
    std::string iscanner::peekFirst() {
        std::string token;

        size_t start = 0;

        while (start < buffer.size() && !std::iswspace(buffer[start])) {
            token.push_back(buffer[start]);
            start++;
        }

        readForward = true;

        return token;
    }

    std::string iscanner::peekNext() {
        if (!next.empty()) {
            return next.token;
        }

        if (curPos < buffer.size()) {
            long long from = curPos;

            if (!readForward) {
                from = tokenEnd;
            }

            while (from > 0 && !std::iswspace(buffer[from])) {
                from--;
            }

            if (std::iswspace(buffer[from])) {
                from++;
            }

            next.tokenStart = from;

            while (from < buffer.size() && !std::iswspace(buffer[from])) {
                next.token.push_back(buffer[from]);
                from++;
            }

            // std::cout << "READ FROM BUFFER TOKEN END: " << from << std::endl;
            // std::cout << "CHAR AT BUFFER[TOKEN END]: \"" << buffer[from] << "\"" << std::endl;

            next.tokenEnd = from;
        } else {
            stream.get() >> next.token;
            stream.get().clear();
            stream.get().ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            buffer.append(next.token);
            buffer.push_back('\n');

            next.tokenStart = curPos;

            while (tokenStart < buffer.size() && std::iswspace(buffer[tokenStart])) {
                tokenStart++;
            }

            next.tokenEnd = buffer.size();
        }

        // std::cout << buffer << std::endl;
        // std::cout << "TOKEN START: " << tokenStart << std::endl;
        // std::cout << "TOKEN END: " << tokenEnd << std::endl;
        // std::cout << "TOKEN GOT: " << token << std::endl;

        readForward = true;

        return next.token;
    }

    std::string iscanner::peekLast() {
        std::string token;

        long long from = buffer.size() - 2;

        if (from <= 0) {
            return token;
        }

        while (from > 0 && !std::iswspace(buffer[from])) {
            from--;
        }

        if (std::iswspace(buffer[from])) {
            from++;
        }

        while (from < buffer.size() - 1) {
            token.push_back(buffer[from]);
            from++;
        }

        readForward = false;

        return token;
    }

    std::string iscanner::peekPrev() {
        std::cout << "PREV: " << prev.token << std::endl;

        if (!prev.empty()) {
            return prev.token;
        }

        long long from = curPos;

        std::cout << "FROM INITIAL: " << from << std::endl;

        if (readForward) {
            from = tokenStart;
        }

        std::cout << "FROM ACTUAL: " << from << std::endl;

        if (from == 0) {
            prev.token = "";
            prev.tokenStart = 0;
            prev.tokenEnd = 0;
            
            return prev.token;
        } else {
            from--;
        }

        while (from - 1 >= 0 && !std::iswspace(buffer[from - 1])) {
            from--;
        }

        prev.tokenStart = from;

        while (from < buffer.size() && !std::iswspace(buffer[from])) {
            prev.token.push_back(buffer[from]);
            from++;
        }

        std::cout << "RETURNING PREV: " << prev.token << std::endl;

        prev.tokenEnd = from;
        readForward = false;

        return prev.token;
    }
}