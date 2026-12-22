#include "../../include/sscanner.hpp"

namespace scanpp {
    std::string sscanner::getNextLine() {
        if (nextLine.valid) {
            readForward = false;
            std::string retVal = std::move(nextLine.line);
            cMin = nextLine.lineStart;
            cMax = nextLine.lineEnd;
            curPos = nextLine.lineEnd;
            clearCache();
            
            return retVal;
        }

        if (!readForward) {
            curPos = cMax;
        }

        internal::Line line = findNextLine(curPos);
        cMin = line.lineStart;
        cMax = line.lineEnd;
        curPos = line.lineEnd;

        readForward = true;
        clearCache();
        return line.line;
    }

    std::string sscanner::peekNextLine() {
        if (nextLine.valid) { return nextLine.line; }

        size_t from = curPos;

        if (!readForward) { from = cMax; }

        nextLine = findNextLine(from);
        return nextLine.line;
    }


    bool sscanner::hasNextLine() {
        if (nextLine.valid) { return true; }

        size_t from = curPos;

        if (!readForward) { from = cMax; }

        nextLine = findNextLine(from);
        return nextLine.valid;
    }

    std::string sscanner::getPrevLine() {
        if (prevLine.valid) {
            readForward = false;
            std::string retVal = std::move(prevLine.line);
            curPos = prevLine.lineStart;
            cMin = prevLine.lineStart;
            cMax = prevLine.lineEnd;
            clearCache();

            return retVal;
        }

        if (readForward) {
            curPos = cMin;
        }

        internal::Line line = findPrevLine(curPos);
        curPos = line.lineStart;
        cMin = line.lineStart;
        cMax = line.lineEnd;

        readForward = false;
        clearCache();
        return line.line;
    }

    std::string sscanner::peekPrevLine() {
        if (prevLine.valid) { return prevLine.line; }

        size_t from = curPos;

        if (readForward) { from = cMin; }

        prevLine = findPrevLine(from);
        return prevLine.line;
    }
 
    bool sscanner::hasPrevLine() {
        if (prevLine.valid) { return true; }

        size_t from = curPos;

        if (readForward) { from = cMin; }

        prevLine = findPrevLine(from);
        return prevLine.valid;
    }
}