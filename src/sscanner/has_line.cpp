#include "../../include/sscanner.hpp"

namespace scanpp {
    bool sscanner::hasNextLine() {
        findNextLine(curPos);
        return true;
    }

    bool sscanner::hasPrevLine() {
        findPrevLine(curPos);
        return false;
    }
}