#include "../../include/iscanner.hpp"

namespace scanpp {
    bool iscanner::hasNext() {
        //if there's stuff in the buffer, then there's a next token
        if (curPos < buffer.size()) {
            return true;
        }

        //we can still get more tokens as long as the stream hasn't reached eof
        return !stream.get().eof();
    }

    bool iscanner::hasPrev() {
        //as long as the current position isn't at the beginning of the buffer, there's something behind it
        return curPos > 0;
    }
}