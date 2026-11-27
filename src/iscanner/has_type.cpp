#include "../../include/iscanner.hpp"
#include "../../include/internal/check_type.hpp"

namespace scanpp {
    bool iscanner::hasFirstChar() {
        return buffer.size() > 0;
    }

    bool iscanner::hasNextChar() {
        return curPos + 1 < buffer.size();
    }

    bool iscanner::hasLastChar() {
        return buffer.size() > 0;
    }

    bool iscanner::hasPrevChar() {
        return curPos >= 1;
    }

    bool iscanner::hasFirstUChar() {
        return buffer.size() > 0;
    }

    bool iscanner::hasNextUChar() {
        return curPos + 1 < buffer.size();
    }

    bool iscanner::hasLastUChar() {
        return buffer.size() > 0;
    }

    bool iscanner::hasPrevUChar() {
        return curPos >= 1;
    }
}