#include "../../include/fscanner.hpp"

namespace scanpp {
    fscanner::fscanner(std::filesystem::path path) : curPos(0), file(path, std::ios::ate) {
        if (!file.is_open()) {
            std::string message("Couldn't open up the file at the specified path: ");
            message += path;
            throw message;
        }

        _size = file.tellg();
        file.seekg(0, std::ios::beg);

        size_t minSize = std::min(_size, 1024UL);
        current.reserve(minSize);
    }

    size_t fscanner::tellg() {

    }

    void fscanner::seekg(long long pos, std::ios::seekdir dir = std::ios::cur) {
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

        file.seekg(pos, dir);

        curPos = std::clamp(seekTo, static_cast<long long>(0), static_cast<long long>(_size));
        tokenStart = curPos;
        tokenEnd = curPos;

        // readForward = true; //Not sure if I should reset it to true every time you seek

        next.clear();
        prev.clear();

        nextLine.invalidate();
        prevLine.invalidate();
    }
}