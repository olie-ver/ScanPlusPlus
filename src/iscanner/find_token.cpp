#include "../../include/iscanner.hpp"

#include <iostream>

namespace scanpp {
    internal::Token iscanner::findNext(long long from) {
        internal::Token token;

        readForward = true;

        if (from < 0) {
            token.first = 0;
            token.last = 0;
            token.token = "";
            return token;
        }

        if (from < buffer.size()) {
            while (from > 0 && !std::iswspace(buffer[from])) {
                from--;
            }

            if (from > 0) {
                from++;
            }

            if (std::iswspace(buffer[from])) {
                while (std::iswspace(buffer[from])) {
                    from++;
                }
            }

            token.first = from;

            while (from < buffer.size() && !std::iswspace(buffer[from])) {
                token.token.push_back(buffer[from]);
                from++;
            }

            token.last = from + 1;
        } else {
            stream.get() >> token.token;
            stream.get().clear();
            stream.get().ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            buffer.append(token.token);
            buffer.push_back('\n');

            token.first = from;

            if (std::iswspace(buffer[from])) {
                token.first++;
            }

            token.last = buffer.size();
        }

        return token;
    }

    internal::Token iscanner::findPrev(long long from) {
        internal::Token token;

        readForward = false;

        if (from <= 0) {
            token.first = 0;
            token.last = 0;
            token.token = "";
            return token;
        }

        from--;

        if (std::iswspace(buffer[from])) {
            while (std::iswspace(buffer[from])) {
                from--;
            }
        }

        while (from - 1 >= 0 && !std::iswspace(buffer[from - 1])) {
            from--;
        }

        token.first = from;
        
        while (from < buffer.size() && !std::iswspace(buffer[from])) {
            token.token.push_back(buffer[from]);
            from++;
        }

        token.last = from;

        return token;
    }
}