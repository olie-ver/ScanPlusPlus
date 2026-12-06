#include "../../include/iscanner.hpp"

namespace scanpp {
    iscanner::iscanner(std::istream& stream) : stream(stream), buffer(), readForward(true), 
        tokenStart(0), tokenEnd(0), curPos(0), next({}), prev({}) {}

    void iscanner::seekg(long long pos, std::ios::seekdir dir) {
        long long seekTo;
        switch (dir) {
            case std::ios::cur:
                seekTo = curPos + pos;
                break;
            case std::ios::beg:
                seekTo = pos;
                break;
            case std::ios::end:
                seekTo = buffer.size() + pos;
                break;
        }

        curPos = std::clamp(seekTo, static_cast<long long>(0), static_cast<long long>(buffer.size()));
        tokenStart = curPos;
        tokenEnd = curPos;

        // readForward = true; //Not sure if I should reset it to true every time you seek

        next.clear();
        prev.clear();

        // nextLine.invalidate();
        // prevLine.invalidate();
    }

    size_t iscanner::tellg() {
        return curPos;
    }

    size_t iscanner::size() {
        return buffer.size();
    }

    void iscanner::clear() {
        curPos = 0;
        buffer.clear();
        stream.get().clear();
        
        next.clear();
        prev.clear();
    }
}