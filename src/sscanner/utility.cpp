#include "../../include/sscanner.hpp"
#include <iostream>

namespace scanpp {
    sscanner::sscanner(std::string_view view) : readForward(true), _size(view.size()), tokenStart(0), 
        tokenEnd(0), curPos(-1), buffer(view), next({}), prev({}), nextLine({}), prevLine({}) {}

    void sscanner::swap(std::string_view view) {
        tokenStart = 0;
        tokenEnd = 0;
        curPos = -1;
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
        const auto offset = static_cast<std::streamoff>(pos);

        curPos = std::clamp(
            offset - 1,
            std::streamoff{-1},
            static_cast<std::streamoff>(_size)
        );

        tokenStart = curPos;
        tokenEnd = curPos;

        next.clear();
        prev.clear();

        nextLine.invalidate();
        prevLine.invalidate();
    }

    void sscanner::seekg(std::streamoff off, std::ios::seekdir dir) {
        std::streamoff pos;

        switch (dir) {
            case std::ios::beg:
                pos = off;
                break;

            case std::ios::cur:
                pos = static_cast<std::streamoff>(curPos) + 1 + off;
                break;

            case std::ios::end:
                pos = static_cast<std::streamoff>(_size) + off + 1;
                break;

            default:
                return;
        }

        seekg(std::streampos(pos));
    }

    std::streampos sscanner::tellg() const {
        return static_cast<std::streampos>(curPos + readForward - (curPos == _size));
    }
}