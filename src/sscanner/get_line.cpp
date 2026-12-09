#include "../../include/sscanner.hpp"

#include <iostream>

//To do: clean this up later

namespace scanpp {
    std::string sscanner::getFirstLine() {
        internal::Line line = findNextLine(0);

        if (!line.valid) {
            return "";
        }

        tokenStart = line.lineStart;
        tokenEnd = line.lineEnd;
        curPos = getNextLinePosition(line.lineEnd);

        readForward = true;

        next.clear();
        prev.clear();
        nextLine.invalidate();
        prevLine.invalidate();

        return line.line;
    }

    std::string sscanner::getLastLine() {
        internal::Line line;

        // A trailing newline creates a final empty line.
        if (_size > 0 && buffer[_size - 1] == '\n') {
            line.valid = true;
            line.lineStart = _size;
            line.lineEnd = _size;
            line.line = "";
        }
        else {
            line = findPrevLine(_size);
        }

        if (!line.valid) {
            return "";
        }

        tokenStart = line.lineStart;
        tokenEnd = line.lineEnd;
        curPos = getPrevLinePosition(line.lineStart);

        readForward = false;

        next.clear();
        prev.clear();
        nextLine.invalidate();
        prevLine.invalidate();

        return line.line;
    }

    std::string sscanner::getNextLine() {
        size_t from = curPos;

        if (!readForward) {
            from = getNextLinePosition(tokenEnd);
        }

        // The final empty line has already been consumed.
        if (from == _size && tokenStart == _size && tokenEnd == _size) {
            return "";
        }

        internal::Line line = nextLine.valid
            ? std::move(nextLine)
            : findNextLine(from);

        if (!line.valid) {
            return "";
        }

        tokenStart = line.lineStart;
        tokenEnd = line.lineEnd;
        curPos = getNextLinePosition(line.lineEnd);

        readForward = true;

        next.clear();
        prev.clear();
        nextLine.invalidate();
        prevLine.invalidate();

        return std::move(line.line);
    }

    std::string sscanner::getPrevLine() {
        // There cannot be a line before the first line.
        if (tokenStart == 0) {
            curPos = 0;
            return "";
        }

        const bool wasReadingForward = readForward;

        internal::Line line = prevLine.valid
            ? std::move(prevLine)
            : findPrevLine(tokenStart);

        if (!line.valid) {
            return "";
        }

        // Preserve the boundary when switching directions.
        // When continuing backward, move before the preceding delimiter.
        if (wasReadingForward) {
            curPos = tokenStart;
        }
        else {
            curPos = getPrevLinePosition(line.lineStart);
        }

        tokenStart = line.lineStart;
        tokenEnd = line.lineEnd;

        readForward = false;

        next.clear();
        prev.clear();
        nextLine.invalidate();
        prevLine.invalidate();

        return line.line;
    }
}
