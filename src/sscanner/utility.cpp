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

    size_t sscanner::size() {
        return _size;
    }

    void sscanner::seekg(long long pos, std::ios::seekdir dir) {
        long long seekTo;
        switch (dir) {
            case std::ios::cur:
                seekTo = curPos + pos;
                break;
            case std::ios::beg:
                seekTo = pos;
                break;
            case std::ios::end:
                seekTo = _size + pos;
                break;
        }

        curPos = std::clamp(seekTo, static_cast<long long>(0), static_cast<long long>(_size));
        tokenStart = curPos;
        tokenEnd = curPos;

        // readForward = true; //Not sure if I should reset it to true every time you seek

        next.clear();
        prev.clear();

        nextLine.invalidate();
        prevLine.invalidate();
    }

    size_t sscanner::tellg() {
        return curPos;
    }
}