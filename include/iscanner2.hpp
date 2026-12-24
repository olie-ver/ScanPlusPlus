#pragma once

#ifndef SCANPP_ISCANNER_CRTP_H
#define SCANPP_ISCANNER_CRTP_H

#include "internal/base.hpp"

#include <istream>

namespace scanpp {
    class iscanner : public internal::scanner_base<iscanner> {
        friend class internal::scanner_base<iscanner>;

        public:
            inline explicit iscanner(std::istream& stream): stream(stream) {
                reset();
            };

            inline void clear() {
                buffer.clear();
                stream.get().clear();
                reset();
            }

            inline size_t size() const { return buffer.size(); }

            //if there's stuff in the buffer, then there's a next token
            //we can still get more tokens as long as the stream hasn't reached eof
            inline bool hasNext() { return curPos < buffer.size() || !stream.get().eof(); }

            //as long as the current position isn't at the beginning of the buffer, there's something behind it
            inline bool hasPrev() { return curPos > 0; }

        private:
            inline char charAt(size_t from) { return buffer[from]; }

            inline internal::Token findNext(size_t from) {
                size_t oldSize = size();

                while (from < oldSize && std::isspace(static_cast<unsigned char>(buffer[from]))) {
                    from++;
                }
                
                if (from >= oldSize) {
                    internal::Token token;
                    stream.get() >> token.token;
                    stream.get().clear();
                    stream.get().ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                
                    buffer.append(token.token);
                    buffer.push_back('\n');
                    token.first = oldSize;

                    if (std::isspace(static_cast<unsigned char>(buffer[oldSize]))) {
                        token.first++;
                    }
                    token.last = buffer.size();
                    return token;
                } else {
                    return internal::scanner_base<iscanner>::findNext(from);
                }
            }

            inline internal::Line findNextLine(size_t from) {
                size_t oldSize = size();
                //If from is past the buffer size or if it's on a (CR)LF
                if (from >= oldSize || buffer[from] == '\r' || buffer[from] == '\n') {
                    internal::Line line{true, oldSize}; //only line.valid and line.lineStart are initialized
                    std::getline(stream.get(), line.line);
                    stream.get().clear();
                    buffer.append(line.line);
                    buffer.push_back('\n');

                    line.lineEnd = buffer.size();
                    oldSize = buffer.size();
                    return line;
                } else {
                    return internal::scanner_base<iscanner>::findNextLine(from);
                }
            }

            std::reference_wrapper<std::istream> stream;
            std::string buffer;
    };
}

#endif