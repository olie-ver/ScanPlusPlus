#include "../../include/iscanner.hpp"

#include <limits>
#include <iostream>

namespace scanpp {
    std::string iscanner::getNext() {
        std::string token;

        if (curPos < buffer.size()) {
            long long from = curPos;
            while (from > 0 && !std::iswspace(buffer[from])) {
                from--;
            }

            while (from < buffer.size() && std::iswspace(buffer[from])) {
                from++;
            }

            while (from < buffer.size() && !std::iswspace(buffer[from])) {
                token.push_back(buffer[from]);
                from++;
            }
            curPos = from;
        } else {
            stream.get() >> token;
            stream.get().clear();
            stream.get().ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            buffer.append(token);
            buffer.push_back('\n');

            curPos = buffer.size();
        }

        return token;
    }

    std::string iscanner::getPrev() {
        std::string token;

        long long from = curPos;

        while (from - 1 > 0 && !std::iswspace(buffer[from - 1])) {
            from--;
        }

        curPos = from;

        while (from < buffer.size() && !std::iswspace(buffer[from])) {
            token.push_back(buffer[from]);
            from++;
        }

        return token;
    }
}