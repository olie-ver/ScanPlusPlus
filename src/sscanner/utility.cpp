#include "../../include/sscanner.hpp"

namespace scanpp {
    sscanner::sscanner(std::string_view view) : tokenStart(0), tokenEnd(0), _size(view.size()), curPos(0), buffer(view) {}

    void sscanner::swap(std::string_view view) {
        tokenStart = 0;
        tokenEnd = 0;
        curPos = 0;
        _size = view.size();
        buffer = view;

        next.clear();
        prev.clear();

        nextLine.clear();
        prevLine.clear();
    }

    size_t sscanner::size() {
        return _size;
    }

    void sscanner::seekg(long long pos) {
        curPos = std::clamp(pos, 0LL, static_cast<long long>(_size));
        tokenStart = curPos;
        tokenEnd = curPos;
        readForward = true;

        next.clear();
        prev.clear();

        nextLine.clear();
        prevLine.clear();
    }

    size_t sscanner::tellg() {
        return curPos;
    }
}