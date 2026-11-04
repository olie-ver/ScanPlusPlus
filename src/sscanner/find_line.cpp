#include "../../include/sscanner.hpp"

#include <iostream>

namespace scanpp {
    sscanner::Line sscanner::findNextLine(long long from) {
        Line line;
        long long start = from + 1;

        while (start > 0 && buffer[start] != '\n') {
            start--;
        }

        if (start > 0 && buffer[start - 1] == '\r') {
            start--;
        }

        line.lineStart = start;

        while (from < _size && buffer[from] != '\n') {
            from++;
        }

        line.lineEnd = from;
        line.valid = true;

        std::cout << "lineStart: " << line.lineStart << std::endl;
        std::cout << "lineEnd: " << line.lineEnd << std::endl;

        return line;
    }

    sscanner::Line sscanner::findPrevLine(long long from) {
        return Line();
    }

    // sscanner::Line sscanner::findPrevLine(long long from) {
    //     Line line;
    //     long long end = from;

    //     while (end > 0 && buffer[end] != '\n') {
    //         end--;
    //     }

    //     if (end > 0 && buffer[end - 1] == '\r') {
    //         end--;
    //     }

    //     line.lineEnd = end;

    //     while (from < _size && buffer[from] != '\n') {
    //         from++;
    //     }

    //     line.lineEnd = from;
    //     line.valid = true;

    //     return line;
    // }
}