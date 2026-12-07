#include "../../include/fscanner.hpp"

#include <iostream>

namespace scanpp {
    fscanner::fscanner(std::filesystem::path path) : readForward(true), _size(-1), curPos(0), bufferPos(-1), 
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

        size_t currentBufferStart = curPos - bufferPos;
        size_t beforeBufferStart = currentBufferStart - before.size();
        size_t afterBufferStart = currentBufferStart + current.size();

        std::cout << "SEEKTO: " << seekTo << std::endl;
        std::cout << "CURPOS: " << curPos << std::endl;
        std::cout << "BUFFERPOS: " << bufferPos << std::endl;
        std::cout << "CURRENTBUFFERSTART: " << currentBufferStart << std::endl;
        std::cout << "BEFOREBUFFERSTART: " << beforeBufferStart << std::endl;
        std::cout << "AFTERBUFFERSTART: " << afterBufferStart << std::endl;

        if (beforeBufferStart <= seekTo && seekTo < currentBufferStart) { //if need to go into backwards buffer
            std::swap(before, current);
            std::swap(before, after);
            before.clear();

            std::cout << "Swapping to before buffer" << std::endl;

            bufferPos = seekTo - beforeBufferStart;
        } else if (afterBufferStart <= seekTo && seekTo <= afterBufferStart + after.size()) { //if need to go into after buffer
            std::swap(before, current);
            std::swap(current, after);
            after.clear();

            std::cout << "Swapping to after buffer" << std::endl;

            bufferPos = seekTo - afterBufferStart;
        } else if (!(currentBufferStart <= seekTo && seekTo < afterBufferStart)){ //if not inside current buffer
            before.clear();
            current.clear();
            after.clear();

            std::cout << "clearing all buffers" << std::endl;

            bufferPos = -1; //it will need to read on the next operation
        } else {
            bufferPos = seekTo - currentBufferStart;

            std::cout << "Not swapping buffers" << std::endl;
        }

        curPos = seekTo;

        //if the position to seek to is between currentBufferStart and afterBufferStart
        //  set curPos to that position, and bufferPos to be that position in the buffer
        //if the position to seek to is between beforeBufferStart and currentBufferStart
        //  swap before and current and then swap before and after, then clear before
        //  original:
        //      before -> before.data()
        //      current -> current.data()
        //      after -> after.data()
        //  want (because I'm supposed to seek backwards into the before buffer,
        //  ie, current points to what came before it, and after points to what was originally being pointed at):
        //      before -> cleared
        //      current -> before.data()
        //      after -> current.data()
        //  swap before and current: 
        //      before -> current.data()
        //      current -> before.data()
        //      after -> after.data()
        //  swap before and after:
        //      before -> after.data()
        //      current -> before.data()
        //      after -> current.data()
        //  clear before:
        //      before -> cleared
        //      current -> before.data()
        //      after -> current.data()

        //if the position to seek to is between afterBufferStart and afterBufferStart + after.size()
        // swap before and current, current and after, then clear after
        //  original:
        //      before -> before.data()
        //      current -> current.data()
        //      after -> after.data()
        //  want:
        //      before -> current.data()
        //      current -> after.data()
        //      after -> cleared
        //  swap before and current:
        //      before -> current.data()
        //      current -> before.data()
        //      after -> after.data()
        //  swap current and after:
        //      before -> current.data()
        //      current -> after.data()
        //      after -> before.data()
        //  clear after:
        //      before -> current.data()
        //      current -> after.data()
        //      after -> cleared
    }

    size_t fscanner::size() {
        return _size;
    }
}