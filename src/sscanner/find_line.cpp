#include "../../include/sscanner.hpp"

#include <cassert>
#include <iostream>

//If findNextLine and findPrevLine work, then so will hasNextLine, hasPrevLine, getFirstLine, getNextLine, getLastLine, and getPrevLine

namespace scanpp {
    sscanner::Line sscanner::findNextLine(long long from) {
        Line line;

        if (from < 0) {
            from = 0;
        }

        size_t start = std::min(static_cast<size_t>(from), _size);

        if (start == _size) {
            if (_size == 0 || buffer[_size - 1] != '\n') {
                return line;
            }

            line.lineStart = _size;
            line.lineEnd = _size;
            line.line = "";
            line.valid = true;

            return line;
        }

        size_t end = start;

        while (end < _size && buffer[end] != '\n') {
            ++end;
        }

        if (end > start && buffer[end - 1] == '\r') {
            --end;
        }

        line.lineStart = start;
        line.lineEnd = end;
        line.line = std::string(buffer.substr(start, end - start));
        line.valid = true;

        return line;
    }

    sscanner::Line sscanner::findPrevLine(long long from) {
        Line line;

        if (from <= 0) {
            return line;
        }

        size_t end = std::min(static_cast<size_t>(from), _size);

        // Skip the delimiter immediately preceding the search position.
        if (end > 0 && buffer[end - 1] == '\n') {
            --end;

            if (end > 0 && buffer[end - 1] == '\r') {
                --end;
            }
        }

        size_t start = end;

        while (start > 0 && buffer[start - 1] != '\n') {
            --start;
        }

        line.lineStart = start;
        line.lineEnd = end;
        line.line = std::string(buffer.substr(start, end - start));
        line.valid = true;

        return line;
    }
}

namespace scanpp {
    size_t sscanner::getNextLinePosition(size_t pos) const {
        if (pos < _size && buffer[pos] == '\r') {
            ++pos;
        }

        if (pos < _size && buffer[pos] == '\n') {
            ++pos;
        }

        return pos;
    }

    size_t sscanner::getPrevLinePosition(size_t pos) const {
        if (pos > 0 && buffer[pos - 1] == '\n') {
            --pos;
        }

        if (pos > 0 && buffer[pos - 1] == '\r') {
            --pos;
        }

        return pos;
    }
}
