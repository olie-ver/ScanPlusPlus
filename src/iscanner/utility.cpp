#include "../../include/iscanner.hpp"

namespace scanpp {
    iscanner::iscanner(std::istream& stream) : stream(stream), buffer(), readForward(true), 
        tokenStart(0), tokenEnd(0), curPos(0), next({}), prev({}) {}

    void iscanner::seekg(std::streampos pos) {
        curPos = std::clamp(pos, static_cast<std::streampos>(0), static_cast<std::streampos>(buffer.size()));
        tokenStart = curPos;
        tokenEnd = curPos;

        next.clear();
        prev.clear();
    }

    void iscanner::seekg(std::streamoff off, std::ios::seekdir dir) {
        std::streampos pos;
        switch (dir) {
            case std::ios::cur:
                pos = curPos + off;
                break;
            case std::ios::beg:
                pos = off;
                break;
            case std::ios::end:
                pos = buffer.size() + off;
                break;
        }

        curPos = std::clamp(pos, static_cast<std::streampos>(0), static_cast<std::streampos>(buffer.size()));
        tokenStart = curPos;
        tokenEnd = curPos;

        next.clear();
        prev.clear();
    }

    std::streampos iscanner::tellg() const {
        return std::streampos{curPos};
    }

    size_t iscanner::size() const {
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