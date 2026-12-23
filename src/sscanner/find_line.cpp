#include "../../include/sscanner.hpp"

namespace scanpp {
    internal::Line sscanner::findNextLine(size_t from) {
        internal::Line line;

        line.valid = from != _size;

        if (from == _size) {
            line.lineStart = _size;
            line.lineEnd = _size;
            return line;
        }

        if (from == 0 && buffer[from] == '\n') {
            line.lineStart = 0;
            line.lineEnd = 1;
            return line;
        } else if (from == 0 && buffer[from] == '\r') {
            if (from + 1 < _size && buffer[from + 1] == '\n') {
                line.lineStart = 0;
                line.lineEnd = 2;
                return line;
            }
        }

        from += buffer[from] == '\r';

        if (buffer[from] != '\n') {
            while (from != 0 && buffer[from] != '\n') {
                from--;
            }
        }

        from += buffer[from] == '\n';

        line.lineStart = from;

        while (from != _size && buffer[from] != '\n') {
            line.push_back(buffer[from]);
            from++;
        }

        from += from != _size && buffer[from] == '\n';

        line.lineEnd = from;

        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        return line;
    }

    internal::Line sscanner::findPrevLine(size_t from) {
        internal::Line line;

        line.valid = from != 0;

        if (from == 0) {
            line.lineStart = 0;
            line.lineEnd = 0;
            return line;
        }

        // If we're not directly ahead of '\n', increase from until we reach the end of the line or buffer
        if (from > 0 && from != _size && buffer[from - 1] != '\n') {
            while (from != _size && buffer[from] != '\n') {
                from++;
            }

            //Move past the \n, if there is one so the next piece of code will work
            from += buffer[from] == '\n';
        }

        line.lineEnd = from;

        //Skip over LF
        from -= from != 0 && buffer[from - 1] == '\n';
        //Skip over CR
        from -= from != 0 && buffer[from - 1] == '\r';

        //Query the token behind from repeatedly
        while (from != 0 && buffer[from - 1] != '\n') {
            line.push_back(buffer[from - 1]);
            from--;
        }

        line.lineStart = from;

        //Remove the CR
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        //Reverse
        std::reverse(line.begin(), line.end());

        return line;
    }
}
