#include "../../include/fscanner.hpp"

#include <iostream>

namespace scanpp {
    fscanner::fscanner(std::filesystem::path path) : readForward(true), needsRead(true), _size(-1), curPos(0), 
        tokenStart(0), tokenEnd(0), file(path, std::ios::ate), before({}), current({}), after({}), next({}), prev({}), 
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
        needsRead = true;
    }

    size_t fscanner::tellg() {
        return curPos;
    }

    void fscanner::close() {
        file.close();
    }

    void fscanner::seekg(long long pos, std::ios::seekdir dir) {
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

        seekTo = std::clamp(seekTo, static_cast<long long>(0), static_cast<long long>(_size));

        file.seekg(seekTo, std::ios::beg);
        tokenStart = seekTo;
        tokenEnd = seekTo;

        next.clear();
        prev.clear();

        nextLine.invalidate();
        prevLine.invalidate();

        std::cout << before.start << std::endl;
        std::cout << current.start << std::endl;
        std::cout << after.start << std::endl;
        std::cout << seekTo << std::endl;

        if (before.start <= seekTo && seekTo < current.start) { //if need to go into backwards buffer
            shiftBufferBackwards();
        } else if (after.start <= seekTo && seekTo <= after.start + after.size()) { //if need to go into after buffer
            shiftBufferForwards();
        } else if (!(current.start <= seekTo && seekTo < after.start)){ //if not inside current buffer
            before.clear();
            current.clear();
            after.clear();

            std::cout << "clearing all buffers" << std::endl;

            needsRead = true;
        } else {
            std::cout << "Not swapping buffers" << std::endl;
        }

        curPos = seekTo;
    }

    size_t fscanner::size() {
        return _size;
    }

    void fscanner::shiftBufferBackwards() { // before -> b.data, cur -> c.data, after -> a.data
        std::cout << "Swapping to before buffer" << std::endl;
        std::swap(before, current); // before -> c.data, cur -> b.data, after -> a.data
        std::swap(before, after); // before -> a.data, cur -> b.data, after -> c.data
        before.clear(); // before -> cleared, cur -> b.data, after -> c.data
    }

    void fscanner::shiftBufferForwards() { // before -> b.data, cur -> c.data, after -> a.data
        std::cout << "Swapping to after buffer" << std::endl;
        std::swap(before, current); // before -> c.data, cur -> b.data, after -> a.data
        std::swap(current, after);  // before -> c.data, cur -> a.data, after -> b.data
        after.clear();              // before -> c.data, cur -> a.data, after -> cleared
    }
}