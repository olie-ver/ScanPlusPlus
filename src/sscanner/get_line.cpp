#include "../../include/sscanner.hpp"

namespace scanpp {
    std::string sscanner::getFirstLine() {
        internal::Line line;
        curPos = 0;

        while (curPos < _size && buffer[curPos] != '\n') {
            line.line.push_back(buffer[curPos]);
            curPos++;
        }

        if (buffer[curPos] == '\n') {
            if (curPos > 0) {
                if (buffer[curPos - 1] == '\r') {
                    line.line.pop_back();
                }
            }
        }

        line.lineStart = 0;
        line.lineEnd = curPos;

        return line.line;
    }
}
