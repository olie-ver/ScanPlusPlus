#include "../../include/sscanner.hpp"

namespace scanpp {

    internal::Line sscanner::findNextLine(std::size_t from) {
        internal::Line line;

        if (from > _size) {
            return line;
        }

        // A trailing newline creates a final empty line.
        if (from == _size) {
            if (_size == 0 || buffer[_size - 1] != '\n') {
                return line;
            }

            line.lineStart = _size;
            line.lineEnd = _size;
            line.line = "";
            line.valid = true;

            return line;
        }

        std::size_t end = from;

        // Find the next newline.
        while (end < _size && buffer[end] != '\n') {
            ++end;
        }

        // Exclude the carriage return in CRLF.
        if (end > from && end < _size && buffer[end - 1] == '\r') {
            --end;
        }

        line.lineStart = from;
        line.lineEnd = end;
        line.line = std::string(buffer.substr(from, end - from));
        line.valid = true;

        return line;
    }


    internal::Line sscanner::findPrevLine(std::size_t from) {
        internal::Line line;

        if (from == 0 || from > _size) {
            return line;
        }

        std::size_t end = from;

        // Skip the delimiter immediately preceding this line.
        if (end > 0 && buffer[end - 1] == '\n') {
            --end;

            if (end > 0 && buffer[end - 1] == '\r') {
                --end;
            }
        }

        std::size_t start = end;

        // Find the preceding newline.
        while (start > 0 && buffer[start - 1] != '\n') {
            --start;
        }

        line.lineStart = start;
        line.lineEnd = end;
        line.line = std::string(buffer.substr(start, end - start));
        line.valid = true;

        return line;
    }


    std::size_t sscanner::getNextLinePosition(std::size_t pos) const {
        if (pos < _size && buffer[pos] == '\r') {
            ++pos;
        }

        if (pos < _size && buffer[pos] == '\n') {
            ++pos;
        }

        return pos;
    }


    std::size_t sscanner::getPrevLinePosition(std::size_t pos) const {
        if (pos > 0 && buffer[pos - 1] == '\n') {
            --pos;
        }

        if (pos > 0 && buffer[pos - 1] == '\r') {
            --pos;
        }

        return pos;
    }

}