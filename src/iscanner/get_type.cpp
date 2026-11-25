#include "../../include/iscanner.hpp"
#include "../../include/internal/check_type.hpp"

namespace scanpp {
    std::optional<bool> iscanner::getNextBool() {
        if (!hasNext()) {
            return std::nullopt;
        }

        if (next.empty()) {
            next = findNext(curPos);
        }

        curPos = next.tokenEnd;
        tokenEnd = next.tokenEnd;
        tokenStart = next.tokenStart;

        std::string token = next.token;

        std::pair<bool, bool> val = internal::isBool(token);

        next.clear();
        prev.clear();

        if (!val.first) {
            return std::nullopt;
        }

        return val.second;
    }

    std::optional<bool> iscanner::getPrevBool() {
        if (!hasPrev()) {
            return std::nullopt;
        }

        if (prev.empty()) {
            prev = findPrev(curPos);
        }

        curPos = prev.tokenEnd;
        tokenEnd = prev.tokenEnd;
        tokenStart = prev.tokenStart;

        std::string token = prev.token;

        std::pair<bool, bool> val = internal::isBool(token);

        next.clear();
        prev.clear();

        if (!val.first) {
            return std::nullopt;
        }

        return val.second;
    }
}