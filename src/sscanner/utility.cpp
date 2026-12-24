#include "../../include/sscanner.hpp"

namespace scanpp {
    sscanner::sscanner(std::string_view view) : readForward(true), cMin(0), cMax(0), curPos(0),
                _size(view.size()), buffer(view), next({}), prev({}), nextLine({}), prevLine({}) {}

    void sscanner::seekg(std::streampos pos) {
        curPos = std::clamp(pos, static_cast<std::streampos>(0), static_cast<std::streampos>(_size));

        cMin = curPos;
        cMax = curPos;

        clearCache();
    }

    void sscanner::seekg(std::streamoff off, std::ios::seekdir dir) {
        std::streampos pos;

        switch (dir) {
            case std::ios::beg:
                pos = off;
                break;
            case std::ios::cur:
                pos = curPos + off;
                break;
            case std::ios::end:
                pos = _size + off;
                break;
        }

        seekg(pos);
    }

    std::streampos sscanner::tellg() const {
        return static_cast<std::streampos>(curPos);
    }

    size_t sscanner::size() const {
        return _size;
    }

    void sscanner::swap(std::string_view view) {
        readForward = true;

        cMin = 0;
        cMax = 0;
        curPos = 0;

        _size = view.size();
        buffer = view;

        clearCache();
    }

    void sscanner::clearCache() {
        next.clear();
        prev.clear();
        nextLine.invalidate();
        prevLine.invalidate();
    }
}