#pragma once

#ifndef SCANPP_FSCANNER_CRTP_H
#define SCANPP_FSCANNER_CRTP_H

#include "internal/base.hpp"

#include <filesystem>
#include <fstream>

#include <iostream>

namespace scanpp {
    class fscanner : public internal::scanner_base<fscanner> {
        friend class internal::scanner_base<fscanner>;

        public:
            inline explicit fscanner(std::filesystem::path path, std::ios::openmode mode = std::ios::in | std::ios::ate): file(path, mode) {
                if (!file.is_open()) {
                    std::string message("Couldn't open up the file at the specified path: ");
                    message += path;
                    throw message;
                }
                reset();
                _size = file.tellg();
                file.seekg(0, std::ios::beg);
            }

            inline explicit fscanner() { reset(); }

            inline void swap(std::filesystem::path path, std::ios::openmode mode = std::ios::in | std::ios::ate) {
                file.close();
                file.clear();
                file.open(path, mode);

                if (!file.is_open()) {
                    std::string message("Couldn't open up the file at the specified path: ");
                    message += path;
                    throw message;
                }
                reset();
                _size = file.tellg();
                file.seekg(0, std::ios::beg);
            }

            inline size_t size() const { return _size; }

            inline void seekg(std::streampos pos) {
                curPos = std::clamp(pos, static_cast<std::streampos>(0), static_cast<std::streampos>(_size));
                cMin = curPos;
                cMax = curPos;

                file.seekg(pos);
                if (before.start <= pos && pos < before.start + before.size()) { shiftBufferBackwards(); } 
                else if (after.start <= pos && pos < after.start + after.size()) { shiftBufferForwards(); } 
                else if (!(current.start <= pos && pos < current.start + current.size())) {
                    before.clear();
                    current.clear();
                    after.clear();
                }
            }

            inline void seekg(std::streamoff off, std::ios::seekdir dir) { scanner_base<fscanner>::seekg(off, dir); }

            inline std::byte getNextByte() { readingForwards = true; return internal::scanner_base<fscanner>::getNextByte(); }
            inline std::byte getPrevByte() { readingForwards = false; return internal::scanner_base<fscanner>::getPrevByte(); }
            inline std::byte peekNextByte() { readingForwards = true; return internal::scanner_base<fscanner>::peekNextByte(); }
            inline std::byte peekPrevByte() { readingForwards = false; return internal::scanner_base<fscanner>::peekPrevByte(); }

            inline bool hasNext() { readingForwards = true; return internal::scanner_base<fscanner>::hasNext(); }
            inline bool hasPrev() { readingForwards = false; return internal::scanner_base<fscanner>::hasPrev(); }
            inline std::string getNext() { readingForwards = true; return internal::scanner_base<fscanner>::getNext(); }
            inline std::string getPrev() { readingForwards = false; return internal::scanner_base<fscanner>::getPrev(); }
            inline std::string peekNext() { readingForwards = true; return internal::scanner_base<fscanner>::peekNext(); }
            inline std::string peekPrev() { readingForwards = false; return internal::scanner_base<fscanner>::peekPrev(); }

            inline bool hasNextLine() { readingForwards = true; return internal::scanner_base<fscanner>::hasNextLine(); }
            inline bool hasPrevLine() { readingForwards = false; return internal::scanner_base<fscanner>::hasPrevLine(); }
            inline std::string getNextLine() { readingForwards = true; return internal::scanner_base<fscanner>::getNextLine(); }
            inline std::string getPrevLine() { readingForwards = false; return internal::scanner_base<fscanner>::getPrevLine(); }
            inline std::string peekNextLine() { readingForwards = true; return internal::scanner_base<fscanner>::peekNextLine(); }
            inline std::string peekPrevLine() { readingForwards = false; return internal::scanner_base<fscanner>::peekPrevLine(); }

        private:
            struct Buffer {
                std::string buf;
                size_t start = -1;

                constexpr void clear() noexcept { buf.clear(); start = 0; }
                constexpr bool empty() const noexcept { return buf.empty(); }
                constexpr size_t size() const noexcept { return buf.size(); }
                constexpr void resize(size_t size) { buf.resize(size); }
                constexpr char* data() noexcept { return buf.data(); }
                constexpr char& operator[](size_t pos) noexcept { return buf[pos]; }
                constexpr friend std::ostream& operator<<(std::ostream& stream, const Buffer& buf) noexcept { return stream << buf.buf; }
            };

            inline void reset() {
                internal::scanner_base<fscanner>::reset();
            }

            inline void clearCache() {
                internal::scanner_base<fscanner>::clearCache();
                before.clear();
                current.clear();
                after.clear();
            }

            inline char charAt(size_t from) {
                //before bounds: [before.start, before.start + before.size() - 1]
                //current bounds: [current.start, current.start + current.size() - 1]
                //after bounds: [after.start, after.start + after.size() - 1]
                if (before.start <= from && from < before.start + before.size()) {
                    shiftBufferBackwards();
                    if (current.empty()) {
                        readBackwards(from);
                    }
                } else if (after.start <= from && from < after.start + after.size()) {
                    shiftBufferForwards();
                    if (current.empty()) {
                        readForwards(from);
                    }
                } else if (!(current.start <= from && from < current.start + current.size())) {
                    before.clear();
                    current.clear();
                    after.clear();
                    if (readingForwards) {
                        readForwards(from);
                    } else {
                        readBackwards(from);
                    }
                }
                size_t bufferPos = from - current.start;
                return current[bufferPos];
            }

            /// @brief Used when you want to make current point at the after buffer
            inline void shiftBufferForwards() { // before -> b.data, cur -> c.data, after -> a.data
                std::swap(before, current);     // before -> c.data, cur -> b.data, after -> a.data
                std::swap(before, after);       // before -> a.data, cur -> b.data, after -> c.data
                before.clear();                 // before -> cleared, cur -> b.data, after -> c.data
            }

            /// @brief Used when you want to make the current buffer point at the before buffer
            inline void shiftBufferBackwards() {    // before -> b.data, cur -> c.data, after -> a.data
                std::swap(before, current);         // before -> c.data, cur -> b.data, after -> a.data
                std::swap(current, after);          // before -> c.data, cur -> a.data, after -> b.data
                after.clear();                      // before -> c.data, cur -> a.data, after -> cleared
            }
 
            /// @brief reads the file into the current buffer from the current position
            inline void readForwards(size_t from) {
                size_t numBytes = std::min(_size - from, BUFFERSIZE);
                current.resize(numBytes);
                file.seekg(from);
                file.read(current.data(), numBytes);
                current.start = from;
            }

            /// @brief reads the file into the current buffer from the position that is at most
            /// BUFFERSIZE bytes away from the current position
            inline void readBackwards(size_t from) {
                size_t readFrom = std::clamp(from - BUFFERSIZE + 1, static_cast<size_t>(0), from);
                file.seekg(readFrom, std::ios::beg);

                //If I'm swapping buffers and from < BUFFERSIZE, don't want to read BUFFERSIZE, want to read from + 1
                size_t numBytes = std::min(from + 1, std::min(_size - readFrom, BUFFERSIZE));
                current.resize(numBytes);
                file.read(current.data(), numBytes);
                current.start = readFrom;
            }

            bool readingForwards = true;
            size_t _size;
            std::ifstream file;
            Buffer before{};
            Buffer current{};
            Buffer after{};

            inline static constinit size_t BUFFERSIZE = 1024;
    };
}

#endif