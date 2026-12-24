#pragma once

#ifndef SCANPP_FSCANNER_CRTP_H
#define SCANPP_FSCANNER_CRTP_H

#include "internal/base.hpp"

#include <filesystem>
#include <fstream>

//Removed the _size field from the other implementations, so this one needs it 

namespace scanpp {
    class fscanner : public internal::scanner_base<fscanner> {
        friend class internal::scanner_base<fscanner>;

        public:
            inline explicit fscanner(std::filesystem::path path): file(path, std::ios::ate) {
                if (!file.is_open()) {
                    std::string message("Couldn't open up the file at the specified path: ");
                    message += path;
                    throw message;
                }
                reset(file.tellg());
                file.seekg(0, std::ios::beg);
            }

            inline void swap(std::filesystem::path path) {
                file.close();
                file.clear();
                file.open(path, std::ios::ate);

                if (!file.is_open()) {
                    std::string message("Couldn't open up the file at the specified path: ");
                    message += path;
                    throw message;
                }
                reset(file.tellg());
                file.seekg(0, std::ios::beg);
            }

            inline void seekg(std::streampos pos) {
                // curPos = std::clamp(pos, static_cast<std::streampos>(0), static_cast<std::streampos>(_size));
                cMin = curPos;
                cMax = curPos;

                file.seekg(pos);

                if (before.start <= pos && pos < current.start) { //if need to go into backwards buffer
                    shiftBufferBackwards();
                } else if (after.start <= pos && pos <= after.start + after.size()) { //if need to go into after buffer
                    shiftBufferForwards();
                } else if (!(current.start <= pos && pos < after.start)){ //if not inside current buffer
                    before.clear();
                    current.clear();
                    after.clear();
                    needsRead = true;
                } 
            }

        private:
            struct Buffer {
                std::string buf;
                size_t start = 0;

                constexpr void clear() noexcept { buf.clear(); start = 0; }
                constexpr bool empty() const noexcept { return buf.empty(); }
                constexpr size_t size() const noexcept { return buf.size(); }
                constexpr void resize(size_t size) { buf.resize(size); }
                constexpr char* data() noexcept { return buf.data(); }
                constexpr char& operator[](size_t pos) noexcept { return buf[pos]; }
                constexpr friend std::ostream& operator<<(std::ostream& stream, const Buffer& buf) noexcept { return stream << buf.buf; }
            };

            inline void reset(size_t newSize) {
                // internal::scanner_base<fscanner>::reset(newSize);
                curPos = -1;
            }

            inline void clearCache() {
                internal::scanner_base<fscanner>::clearCache();
                before.clear();
                current.clear();
                after.clear();
            }

            inline char charAt(size_t from) {
                if (before.start <= from && from < current.start) { //if need to go into backwards buffer
                    shiftBufferBackwards();
                    if (current.empty()) { //only read if there's nothing in the buffer
                        readBackwards();
                    }
                } else if (from > current.start + current.size()) { //if need to go into after buffer
                    shiftBufferForwards();
                    if (current.empty()) { //only read if there's nothing in the buffer
                        readForwards();
                    }
                } else if (!(current.start <= from && from < after.start)) { //if not inside current buffer
                    curPos = from;
                    clearCache();
                    if (readForward) { //If I'm getting the next thing, it's better to read forwards
                        readForwards();
                    } else {
                        readBackwards(); //If I'm getting the previous thing, it's better to read backwards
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
            inline void readForwards() {
                // size_t numBytes = std::min(_size - curPos, BUFFERSIZE);
                // current.resize(numBytes);
                file.seekg(curPos);
                // file.read(current.data(), numBytes);
                current.start = curPos;
            }

            /// @brief reads the file into the current buffer from the position that is at most
            /// BUFFERSIZE bytes away from the current position
            inline void readBackwards() {
                size_t readFrom = std::clamp(curPos - BUFFERSIZE + 1, static_cast<size_t>(0), curPos);
                file.seekg(readFrom, std::ios::beg);

                //If I'm swapping buffers and curPos < BUFFERSIZE, don't want to read BUFFERSIZE, want to read curPos + 1
                // size_t numBytes = std::min(curPos + 1, std::min(_size - readFrom, BUFFERSIZE));
                // current.resize(numBytes);
                // file.read(current.data(), numBytes);
                current.start = readFrom;
            }

            bool needsRead = true;
            std::ifstream file;
            Buffer before{};
            Buffer current{};
            Buffer after{};

            inline static const size_t BUFFERSIZE = 1024;
        
        protected:
    };
}

#endif