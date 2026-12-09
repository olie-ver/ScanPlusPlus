#include "../../include/sscanner.hpp"

namespace scanpp {
    sscanner::sscanner(std::string_view view) : readForward(true), _size(view.size()), tokenStart(0), 
        tokenEnd(0), curPos(0), buffer(view), next({}), prev({}), nextLine({}), prevLine({}) {}

    void sscanner::swap(std::string_view view) {
        tokenStart = 0;
        tokenEnd = 0;
        curPos = 0;
        _size = view.size();
        buffer = view;

        readForward = true;

        next.clear();
        prev.clear();

        nextLine.invalidate();
        prevLine.invalidate();
    }

    size_t sscanner::size() const {
        return _size;
    }

    void sscanner::seekg(std::streampos pos) {
        curPos = std::clamp(pos, static_cast<std::streampos>(0), static_cast<std::streampos>(_size));

        next.clear();
        prev.clear();

        nextLine.invalidate();
        prevLine.invalidate();
    }

    void sscanner::seekg(std::streamoff off, std::ios::seekdir dir) {
        std::streampos pos;
        switch (dir) {
            case std::ios::cur:
                pos = curPos + off;
                break;
            case std::ios::beg:
                pos = off;
                break;
            case std::ios::end:
                pos = off + _size;
                break;
        }

        curPos = std::clamp(pos, static_cast<std::streampos>(0), static_cast<std::streampos>(_size));
        tokenStart = curPos;
        tokenEnd = curPos;

        next.clear();
        prev.clear();

        nextLine.invalidate();
        prevLine.invalidate();
    }

    std::streampos sscanner::tellg() const {
        return static_cast<std::streampos>(curPos);
    }
}