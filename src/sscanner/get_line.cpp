#include "../../include/sscanner.hpp"

namespace scanpp {
    std::string sscanner::getFirstLine() {
        Line line = findNextLine(0);
        if (line.valid) {
            curPos = line.lineEnd;
            tokenEnd = line.lineEnd;
            tokenStart = line.lineStart;
            return line.line;
        }

        return "";
    }

    std::string sscanner::getNextLine() {
        if (!readForward) {
            curPos = tokenEnd;
        }

        if (nextLine.valid) {
            curPos = nextLine.lineEnd;
            tokenEnd = nextLine.lineEnd;
            tokenStart = nextLine.lineStart;
            std::string line = std::move(nextLine.line);

            nextLine.invalidate();
            prevLine.invalidate();
            return line;
        }

        Line line = findNextLine(curPos);
        if (line.valid) {
            curPos = line.lineEnd;
            tokenEnd = line.lineEnd;
            tokenStart = line.lineStart;
            std::string retLine = std::move(line.line);

            nextLine.invalidate();
            prevLine.invalidate();
            return retLine;
        }
        return "";
    }

    std::string sscanner::getLastLine() {
        Line line = findPrevLine(_size);
        if (line.valid) {
            curPos = line.lineStart;
            tokenStart = line.lineStart;
            tokenEnd = line.lineEnd;
            return line.line;
        }

        return "";
    }

    std::string sscanner::getPrevLine() {
        if (readForward) {
            curPos = tokenStart;
        }

        if (prevLine.valid) {
            curPos = prevLine.lineStart;
            tokenStart = prevLine.lineStart;
            tokenEnd = prevLine.lineEnd;
            std::string line = std::move(prevLine.line);

            nextLine.invalidate();
            prevLine.invalidate();
            return line;
        }

        Line line = findPrevLine(curPos);
        if (line.valid) {
            curPos = line.lineStart;
            tokenStart = line.lineStart;
            tokenEnd = line.lineEnd;
            std::string retLine = std::move(line.line);

            nextLine.invalidate();
            prevLine.invalidate();
            return retLine;
        }
        return "";
    }
}