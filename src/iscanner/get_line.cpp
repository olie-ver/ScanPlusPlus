#include "../../include/iscanner.hpp"

#include <iostream>

namespace scanpp {
    std::string iscanner::getFirstLine() {
        if (buffer.size() == 0) {
            return "";
        }

        readForward = true;

        std::string line;
        tokenStart = 0;
        curPos = 0;
        while (curPos < buffer.size() && buffer[curPos] != '\n') {
            line.push_back(buffer[curPos]);
            curPos++;
        }

        tokenEnd = curPos;

        return line;
    }

    std::string iscanner::getNextLine() {
        if (buffer.size() != 0 && buffer[curPos] == '\n') {
            curPos++;
        }

        if (curPos < buffer.size()) {
            std::string token;
                
            size_t from = curPos;

            while (from > 0 && buffer[from] != '\n') {
                from--;
            }

            if (buffer[from] == '\n') {
                from++;
            }

            tokenStart = from;
            size_t to = curPos;

            while (to < buffer.size() && buffer[to] != '\n') {
                to++;
            }

            tokenEnd = to;
            curPos = to;

            readForward = true;

            token = std::string(buffer.begin() + from, buffer.begin() + to);
            return token;

        } else {
            std::string line;
            std::getline(stream.get(), line);
            stream.get().clear();

            buffer.append(line);
            buffer.push_back('\n');

            tokenStart = curPos;
            tokenEnd = buffer.size() - 1;
            curPos = buffer.size() - 1;

            readForward = true;

            return line;
        }
    }

    std::string iscanner::getPrevLine() {
        if (buffer.size() == 0 || curPos == 0) {
            return "";
        }
        std::string line;

        if (readForward) {
            curPos = tokenStart - 1;
        }

        size_t from = curPos;

        if (buffer[from] == '\n') {
            from--;
        }

        while (from > 0 && buffer[from] != '\n') {
            from--;
        }

        if (buffer[from] == '\n') {
            from++;
        }

        tokenStart = from;

        size_t to = curPos;
        while (to < buffer.size() && buffer[to] != '\n') {
            to++;
        }

        tokenEnd = to;
        curPos = tokenStart;

        readForward = false;
        return std::string(buffer.begin() + from, buffer.begin() + to);
    }

    std::string iscanner::getLastLine() {
        if (buffer.size() == 0) {
            return "";
        }
        
        readForward = false;

        tokenEnd = buffer.size() - 1;
        curPos = buffer.size() - 2;

        while (curPos > 0 && buffer[curPos] != '\n') {
            curPos--;
        }

        if (buffer[curPos] == '\n') {
            curPos++;
        }

        tokenStart = curPos;
        curPos = buffer.size();

        return std::string(buffer.begin() + tokenStart, buffer.begin() + tokenEnd);
    }
}