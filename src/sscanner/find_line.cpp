#include "../../include/sscanner.hpp"

#include <iostream>

//If findNextLine and findPrevLine work, then so will hasNextLine, hasPrevLine, getFirstLine, getNextLine, getLastLine, and getPrevLine

namespace scanpp {
    sscanner::Line sscanner::findNextLine(long long from) {
        Line line;
        readForward = true;

        if (from >= _size - 1) {
            line.lineStart = _size - 1;
            line.lineEnd = _size - 1;
            line.line = "";
            line.valid = true;
            return line;
        }

        // while (from > 0 && buffer[from] != '\r' && buffer[from] != '\n') {
        while (from >= 0  && buffer[from] != '\n') {
            from--;
        }

        if (buffer[from] == '\n') { // '\n' is when the previous line ends, therefore this line starts on the next non-newline character
            from++;
        }

        line.lineStart = from;

        if (from < 0) {
            from++;
        }

        while (from < _size && buffer[from] != '\n') {
            line.line.push_back(buffer[from]);
            from++;
        }

        if (line.line.size() > 0 && line.line.back() == '\r') {
            line.line.pop_back();
        }

        line.lineEnd = from; //the line ends on the newline character

        line.valid = true;
        return line;
    }

    sscanner::Line sscanner::findPrevLine(long long from) {
        Line line;
        readForward = false;
    }

}