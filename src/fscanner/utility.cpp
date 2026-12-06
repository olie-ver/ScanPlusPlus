#include "../../include/fscanner.hpp"

#include <iostream>

namespace scanpp {
    fscanner::fscanner(std::filesystem::path path) : readForward(true), _size(-1), curPos(-1), bufferPos(-1), 
        tokenStart(0), tokenEnd(0), file(path, std::ios::ate), before(), current(), after(), next({}), prev({}), 
        nextLine({}), prevLine({})
    {
        if (!file.is_open()) {
            std::cout << "File not open" << std::endl;
            std::string message("Couldn't open up the file at the specified path: ");
            message += path;
            throw message;
        }

        _size = file.tellg();
        file.seekg(0, std::ios::beg);

        std::cout << "CONSTRUCTED FSCANNER FROM PATH: " << path << std::endl;
    }

    void fscanner::swap(std::filesystem::path path) {
        file.close();
        file.clear();
        file.open(path, std::ios::ate);

        if (!file.is_open()) {
            std::string message("Couldn't open up the file at the specified path: ");
            message += path;
            throw message;
        }

        _size = file.tellg();
        file.seekg(0, std::ios::beg);

        curPos = -1;
        bufferPos = -1;

        std::cout << "SWAPPED TO: " << path << std::endl;
    }

    size_t fscanner::tellg() {
        return curPos;
    }

    void fscanner::close() {
        file.close();
    }

    // void fscanner::seekg(long long pos, std::ios::seekdir dir = std::ios::cur) {
    //     long long seekTo;
    //     switch (dir) {
    //         case std::ios::cur:
    //             seekTo = curPos + pos;
    //             break;
    //         case std::ios::beg:
    //             seekTo = pos;
    //             break;
    //         case std::ios::end:
    //             seekTo = _size + pos;
    //             break;
    //     }

    //     file.seekg(pos, dir);

    //     curPos = std::clamp(seekTo, static_cast<long long>(0), static_cast<long long>(_size));
    //     tokenStart = curPos;
    //     tokenEnd = curPos;

    //     next.clear();
    //     prev.clear();

    //     nextLine.invalidate();
    //     prevLine.invalidate();
    // }

    size_t fscanner::size() {
        return _size;
    }
}