#include "../../include/sscanner.hpp"

namespace scanpp {
    bool sscanner::hasNextLine() {
        if (nextLine.valid) {
            return true;
        } 

        long long from = curPos;
        if (!readForward) {
            from = tokenEnd; //bad naming, but tokenEnd is also the boundary between lines
        }

        if (from >= _size) {
            nextLine.invalidate();
            return false;
        }

        nextLine = findNextLine(from);
        return nextLine.valid;
    }

    bool sscanner::hasPrevLine() {
        if (prevLine.valid) {
            return true;
        }

        long long from = curPos;
        if (readForward) {
            from = tokenStart; //bad naming, but tokenStart is also the boundary between lines
        }

        if (from <= 0) {
            prevLine.invalidate();
            return false;
        }

        prevLine = findPrevLine(from);
        return prevLine.valid;
    }


    // std::string sscanner::getFirstLine() {
        // Line line;

        // curPos = 0;
        // line.lineStart = 0;

        // while (curPos < _size && buffer[curPos] != '\n') {
        //     line.line.push_back(buffer[curPos]);
        //     curPos++;
        // }

        // if (line.line.back() == '\r') {
        //     line.line.pop_back();
        // }

        // line.lineEnd = curPos;

        // assert(line.line.back() != '\n' && line.line.back() != '\r');

        // line.valid = true;

        // return line.line;
    // }

    // std::string sscanner::getNextLine() {
    //     Line line;

    //     long long from = curPos;

    //     while (from > 0 && buffer[from] != '\n' && buffer[from] != '\r') {
    //         from--;
    //     }

    //     if (from == 0) {
    //         if (buffer[from] == '\r' || buffer[from] == '\n') {
    //             line.line = "";
    //             line.lineStart = from;
    //             line.lineEnd = from;
    //             line.valid = true;
    //             return line.line;
    //         }
    //     }

    //     long long to = from;

    //     // Line line;

    //     // long long from = curPos;

    //     // std::cout << "getNextLine from: " << from << std::endl;

    //     // if (curPos >= _size) {
    //     //     return "";
    //     // }

    //     // while (from > 0 && buffer[from] != '\n') {
    //     //     from--;
    //     // }

    //     // if (buffer[from] == '\r') {
    //     //     from++;
    //     // }

    //     // std::cout << "getNextLine lineStart: " << from << std::endl;

    //     // line.lineStart = from;
    //     // long long to = from;

    //     // if (buffer[from] == '\n') {
    //     //     to++;
    //     // }

    //     // while (to < _size && buffer[to] != '\n') {
    //     //     line.line.push_back(buffer[to]);
    //     //     to++;
    //     // }

    //     // if (line.line.back() == '\r') {
    //     //     line.line.pop_back();
    //     // }

    //     // std::cout << "getNextLine lineEnd: " << to << std::endl;

    //     // line.lineEnd = to;
    //     // curPos = to;
    //     // return line.line;
    // }

    // std::string sscanner::getLastLine() {
    //     Line line;

    //     curPos = _size - 1;
    //     line.lineEnd = curPos;
        
    //     while (curPos >= 0 && buffer[curPos] != '\n') {
    //         line.line.push_back(buffer[curPos]);
    //         curPos--;
    //     }

    //     if (buffer[curPos] == '\n') {
    //         if (curPos - 1 >= 0 && buffer[curPos - 1] == '\r') {
    //             curPos--;
    //         } 
    //         line.lineStart = curPos;
    //     }

    //     std::reverse(line.line.begin(), line.line.end());

    //     return line.line;
    // }

    // std::string sscanner::getPrevLine() {
    //     Line line;

    //     long long from = curPos;

    //     while (from > 0 && buffer[from] != '\n') {
    //         from--;
    //     }

    //     if (buffer[from] == '\n') {
    //         from++;
    //     }

    //     line.lineStart = from;

    //     long long to = from;
    //     if (buffer[from] == '\n') {
    //         to++;
    //     }

    //     while (to < _size && buffer[to] != '\n') {
    //         line.line.push_back(buffer[to]);
    //         to++;
    //     }

    //     if (line.line.back() == '\r') {
    //         line.line.pop_back();
    //     }

    //     line.lineEnd = to;
    //     curPos = to;
    //     return line.line;
    // }
}