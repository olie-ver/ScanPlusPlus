#include "../../include/iscanner.hpp"

namespace scanpp {
    std::string iscanner::peekFirst() {
        std::string token;

        size_t start = 0;

        while (start < buffer.size() && !std::iswspace(buffer[start])) {
            token.push_back(buffer[start]);
            start++;
        }

        return token;
    }
}