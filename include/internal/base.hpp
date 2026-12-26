#pragma once

#ifndef SCANPP_SCANNER_BASE_H
#define SCANPP_SCANNER_BASE_H

#include "check_type.hpp"
#include "data_structs.hpp"

#include <type_traits>
#include <ios>

namespace scanpp::internal {
    template <typename T>
    concept ScannableType = std::is_fundamental_v<T> && !std::is_same_v<T, char> && !std::is_same_v<T, unsigned char>;

    template <class Derived>
    class scanner_base {
        public:
            /////////////////////////////////////
            ////////////// UTILITY //////////////
            /////////////////////////////////////

            /// @brief Allows you to seek within the buffer.
            ///     Clamps out of boundary positions to within the buffer
            /// @param pos the position in the buffer
            inline void seekg(std::streampos pos) {
                curPos = std::clamp(pos, static_cast<std::streampos>(0), static_cast<std::streampos>(size()));

                cMin = curPos;
                cMax = curPos;

                clearCache();
            }

            /// @brief Allows you to seek within the buffer.
            ///     Clamps out of boundary positions to within the buffer
            /// @param off the offset of how much you want to move in
            /// @param dir the direction within the buffer
            inline void seekg(std::streamoff off, std::ios::seekdir dir) {
                std::streampos pos;

                switch (dir) {
                    case std::ios::beg:
                        pos = off;
                        break;
                    case std::ios::cur:
                        pos = curPos + off;
                        break;
                    case std::ios::end:
                        pos = size() + off;
                        break;
                }

                self().seekg(pos);
            }

            /// @brief Gets the current position of the cursor, see curPos in the protected fields
            inline std::streampos tellg() const {  return static_cast<std::streampos>(curPos); }

            /// @brief Gets the size of the underlying contents
            inline size_t size() const { return self().size(); }

            //////////////////////////////////////
            //////////////// BYTE ////////////////
            //////////////////////////////////////

            /// @brief Checks if there's another byte in the buffer
            inline bool hasNextByte() { return readForward ? curPos != size() : cMax != size(); }

            /// @brief Checks if there's a previous byte in the buffer
            inline bool hasPrevByte() { return readForward ? cMin != 0 : curPos != 0; }

            /// @brief Gets the next byte in the buffer
            /// @return The next byte in the buffer. If there is none, it will return a byte of all 0's
            inline std::byte getNextByte() { 
                if (!readForward) { curPos = cMax; }
                readForward = true;
                cMin = curPos;
                cMax = curPos;

                if (curPos == size()) { return std::byte{0}; }
                std::byte retVal = std::byte{static_cast<unsigned char>(self().charAt(curPos))};
                curPos++;
                cMax = curPos;
                return retVal;
            }

            /// @brief Gets the prev byte in the buffer
            /// @return The prev byte in the buffer. If there is none, it will return a byte of all 0's
            inline std::byte getPrevByte() {
                if (readForward) { curPos = cMin; }
                readForward = false;
                cMin = curPos;
                cMax = curPos;

                if (curPos == 0) { return std::byte{0}; }
                curPos--;
                cMin = curPos;
                return std::byte{static_cast<unsigned char>(self().charAt(curPos))};
            }

            /// @brief Gets the next byte in the buffer
            /// @return The next byte in the buffer. If there is none, it will return a byte of all 0's
            /// Does not modify the cursor position
            inline std::byte peekNextByte() {
                const size_t from = readForward ? curPos : cMax;
                if (from == size()) { return std::byte{0}; }
                return std::byte{static_cast<unsigned char>(self().charAt(from))};
            }

            /// @brief Gets the prev byte in the buffer
            /// @return The prev byte in the buffer. If there is none, it will return a byte of all 0's
            /// Does not modify the cursor position
            inline std::byte peekPrevByte() {
                const size_t from = readForward ? cMin : curPos;
                if (from == 0) { return std::byte{0}; }
                return std::byte{static_cast<unsigned char>(self().charAt(from - 1))};
            }

            ///////////////////////////////////////
            //////////////// TOKEN ////////////////
            ///////////////////////////////////////

            /// @brief returns true if there's another token ahead of the current position
            inline bool hasNext() {
                if (!next.empty()) { return true; }
                const size_t from = readForward ? curPos : cMax;
                next = self().findNext(from);
                return !next.empty();
            }

            /// @brief returns true if there's another token before the current position
            inline bool hasPrev() {
                if (!prev.empty()) { return true; }
                const size_t from = readForward ? cMin : curPos;
                prev = self().findPrev(from);
                return !prev.empty();
            }

            /// @brief gets the next token in the buffer
            /// @return returns the empty string if you read past the buffer
            /// Consumes up to the last non-whitespace character in the next token
            inline std::string getNext() {
                if (next.empty()) {
                    const size_t from = readForward ? curPos : cMax;
                    next = self().findNext(from);
                }

                readForward = true;
                cMin = next.first;
                cMax = next.last;
                curPos = next.last;
                
                std::string retVal = std::move(next.token);
                clearCache();
                return retVal;
            }

            /// @brief gets the previous token in the buffer.
            /// This does not modify the position in the buffer
            inline std::string getPrev() {
                if (prev.empty()) {
                    const size_t from = readForward ? cMin : curPos;
                    prev = self().findPrev(from);
                }
                
                readForward = false;
                curPos = prev.first;
                cMin = prev.first;
                cMax = prev.last;

                std::string retVal = std::move(prev.token);
                clearCache();
                return retVal;
            }

            /// @brief gets the next token in the buffer.
            /// This does not modify the position in the buffer
            inline std::string peekNext() {
                if (!self().hasNext()) { return ""; }
                const size_t from = readForward ? curPos : cMax;
                next = self().findNext(from);
                return next.token;
            }
            
            /// @brief gets the previous token in the buffer.
            /// This does not modify the position in the buffer
            inline std::string peekPrev() {
                if (!self().hasPrev()) { return ""; }
                const size_t from = readForward ? cMin : curPos;
                prev = self().findPrev(from);
                return prev.token;
            }

            //////////////////////////////////////
            //////////////// LINE ////////////////
            //////////////////////////////////////

            /// @brief Returns true if there's another line ahead of the current position
            inline bool hasNextLine() {
                if (nextLine.valid) { return true; }
                const size_t from = readForward ? curPos : cMax;
                nextLine = self().findNextLine(from);
                return nextLine.valid;
            }

            /// @brief Returns true if there's another line before the current position
            inline bool hasPrevLine() {
                if (prevLine.valid) { return true; }
                const size_t from = readForward ? cMin : curPos;
                prevLine = self().findPrevLine(from);
                return prevLine.valid;
            }

            /// @brief Gets the next line in the buffer. Returns "" if there's not another line or if the next line is empty
            /// Consumes up to the last character in the line, either '\n' or the last character in the buffer
            /// But does not return any newline or carriage return characters
            inline std::string getNextLine() {
                if (!nextLine.valid) {
                    const size_t from = readForward ? curPos : cMax;
                    nextLine = self().findNextLine(from);
                }

                readForward = true;
                cMin = nextLine.lineStart;
                cMax = nextLine.lineEnd;
                curPos = nextLine.lineEnd;

                std::string retVal = std::move(nextLine.line);
                clearCache();
                return retVal;
            }

            /// @brief Gets the previous line in the buffer. Returns "" if there's not a previous line or if the prev line is empty
            /// Consumes up to the last character in the line, either '\r' or the first character in the buffer
            /// But does not return any newline or carriage return characters
            inline std::string getPrevLine() {
                if (!prevLine.valid) {
                    const size_t from = readForward ? cMin : curPos;
                    prevLine = self().findPrevLine(from);
                }
                
                readForward = false;
                curPos = prevLine.lineStart;
                cMin = prevLine.lineStart;
                cMax = prevLine.lineEnd;

                std::string retVal = std::move(prevLine.line);
                clearCache();
                return retVal;
            }

            /// @brief Gets the next line in the buffer. Returns "" if there's not another line or if the next line is empty
            /// Consumes up to the last character in the line, either '\n' or the last character in the buffer
            /// But does not return any newline or carriage return characters.
            /// This does not modify the position in the buffer
            inline std::string peekNextLine() {
                if (!self().hasNextLine()) { return ""; }
                return nextLine.line;
            }

            /// @brief Gets the next line in the buffer. Returns "" if there's not a previous line or if the prev line is empty
            /// Consumes up to the last character in the line, either '\n' or the last character in the buffer
            /// But does not return any newline or carriage return characters.
            /// This does not modify the position in the buffer
            inline std::string peekPrevLine() {
                if (!self().hasPrevLine()) { return ""; }
                return prevLine.line;
            }

            ///////////////////////////////////////
            //////////////// PARSE ////////////////
            ///////////////////////////////////////

            template <ScannableType T>
            inline bool nextIs(size_t base = 0) {
                if (!self().hasNext()) { return false; }
                return getAs<T>(next.token, base).has_value();
            }

            template <ScannableType T>
            inline bool prevIs(size_t base = 0) {
                if (!self().hasPrev()) { return false; }
                return getAs<T>(prev.token, base).has_value();
            }

            template <ScannableType T>
            inline std::optional<T> getNextAs(size_t base = 0) {
                if (!self().hasNext()) {
                    curPos = size();
                    cMax = size();
                    cMin = size();
                    return std::nullopt;
                }

                readForward = true;
                curPos = next.last;
                cMax = next.last;
                cMin = next.first;

                std::optional<T> val = getAs<T>(next.token, base);
                clearCache();
                return val;
            }

            template <ScannableType T>
            inline std::optional<T> getPrevAs(size_t base = 0) {
                if (!self().hasPrev()) {
                    curPos = 0;
                    cMin = 0;
                    cMax = 0;
                    return std::nullopt;
                }

                readForward = false;
                curPos = prev.first;
                cMin = prev.first;
                cMax = prev.last;

                std::optional<T> val = getAs<T>(prev.token, base);
                clearCache();
                return val;
            }

        private:
            Derived& self() { return static_cast<Derived&>(*this); }
            const Derived& self() const { return static_cast<const Derived&>(*this); }

        protected:
            /// @brief Prevents instantiation of the base class
            scanner_base() = default;
            /// @brief Prevents accidental deletion
            ~scanner_base() = default;

            /// @brief Clears the cache for tokens and lines
            inline constexpr void clearCache() {
                next.clear();
                prev.clear();
                nextLine.invalidate();
                prevLine.invalidate();
            }

            /// @brief Resets scanner state with a new size
            inline void reset() {
                readForward = true;
                curPos = 0;
                cMin = 0;
                cMax = 0;
                self().clearCache();
            }

            inline Token findNext(size_t from) {
                Token token{size(), size()};
                if (from >= size()) {
                    return token;
                }

                if (std::isspace(static_cast<unsigned char>(self().charAt(from)))) {
                    while (from != size() && std::isspace(static_cast<unsigned char>(self().charAt(from)))) {
                        from++;
                    }

                    if (from == size()) {
                        return token;
                    }
                } else {
                    while (from != -1 && !std::isspace(static_cast<unsigned char>(self().charAt(from)))) {
                        from--;
                    }
                    from++;
                }   

                token.first = from;
                while (from != size() && !std::isspace(static_cast<unsigned char>(self().charAt(from)))) {
                    token.push_back(self().charAt(from));
                    from++;
                }
                token.last = from;

                return token;
            }

            inline Token findPrev(size_t from) {
                Token token{0, from};

                if (from == -1 || from == 0) {
                    return token;
                }

                from--;

                if (std::isspace(static_cast<unsigned char>(self().charAt(from)))) {
                    //Read past all that whitespace to the end of the token;
                    while (from != -1 && std::isspace(static_cast<unsigned char>(self().charAt(from)))) {
                        from--;
                    }

                    //At then end of this loop, we are either past the beginning of the buffer
                    //  or we are on a non-whitespace character
                    //So if we are at -1, then we've reached the beginning and there is nothing "previous of the last token"
                    if (from == -1) {
                        return token;
                    }
                } else {
                    //Read to the end of the token's bounds
                    while (from != size() && !std::isspace(static_cast<unsigned char>(self().charAt(from)))) {
                        from++;
                    }
                    //At the end of this loop, we are either at the end of the buffer
                    //  or we are on a whitespace character
                    //So decrement regardless
                    from--;
                }
                token.last = from + 1;

                while (from != -1 && !std::isspace(static_cast<unsigned char>(self().charAt(from)))) {
                    token.push_back(self().charAt(from));
                    from--;
                }
                //At the end of this loop, we are either on a whitespace character,
                //  or past the beginning of the buffer
                //So increment if we are past the beginning
                from += from == -1 || std::isspace(static_cast<unsigned char>(self().charAt(from)));
                token.first = from;
                std::reverse(token.begin(), token.end());

                return token;
            }

            inline Line findNextLine(size_t from) {
                Line line;
                line.valid = from != size();
                line.lineStart = from;

                if (from == size()) {
                    line.lineEnd = from;
                    return line;
                }

                char start = self().charAt(from);
                if (start == '\n') {
                    if (from == 0) { //if starting on a newline, stop
                        line.lineEnd = 1;
                        return line;
                    } else if (self().charAt(from - 1) == '\n') { //if the previous char is a newline, stop
                        line.lineEnd = from + 1;
                        return line;
                    } else { //move past bc the next line is after this delimiter (necessary for when getNext() gets the last token in a line)
                        from++;
                        line.lineStart = from;
                    }
                } else if (start == '\r' && from + 1 < size() && self().charAt(from + 1) == '\n') { //if on CRLF
                    if (from == 0) { //if starting on CRLF. stop
                        line.lineEnd = 2;
                        return line;
                    } else if (self().charAt(from - 1) == '\n') { //if the previous char is a newline, stop
                        line.lineEnd = from + 2;
                        return line;
                    } else { //move past this delimiter
                        from += 2;
                        line.lineStart = from;
                    }
                } else { //not on delimiter, so search backwards to the beginning this line
                    while (from != 0 && self().charAt(from) != '\n') {
                        from--;
                    }
                    from += self().charAt(from) == '\n';
                    line.lineStart = from;
                }

                while (from != size() && self().charAt(from) != '\n') {
                    line.push_back(self().charAt(from));
                    from++;
                }

                if (from != size() && self().charAt(from) == '\n') {
                    from++;
                }

                line.lineEnd = from;

                if (!line.empty() && line.back() == '\r') {
                    line.pop_back();
                }

                return line;
            }

            inline Line findPrevLine(size_t from) {
                Line line;
                line.valid = from != 0;

                if (from == 0) {
                    line.lineStart = 0;
                    line.lineEnd = 0;
                    return line;
                }

                // If we're not directly ahead of '\n', increase from until we reach the end of the line or buffer
                if (from > 0 && from != size() && self().charAt(from - 1) != '\n') {
                    while (from != size() && self().charAt(from) != '\n') {
                        from++;
                    }
                    //Move past the \n, if there is one so the next piece of code will work
                    from += self().charAt(from) == '\n';
                }
                line.lineEnd = from;
                //Skip over LF
                from -= from != 0 && self().charAt(from - 1) == '\n';
                //Skip over CR
                from -= from != 0 && self().charAt(from - 1) == '\r';

                //Query the token behind from repeatedly
                while (from != 0 && self().charAt(from - 1) != '\n') {
                    line.push_back(self().charAt(from - 1));
                    from--;
                }
                line.lineStart = from;

                //Remove the CR
                if (!line.empty() && line.back() == '\r') {
                    line.pop_back();
                }
                //Reverse
                std::reverse(line.begin(), line.end());
                return line;
            }

            /// @brief This value is either true or false.
            /// A value of true means that the scanner continue reading forwards
            /// A value of false means that scanner is reading backwards
            bool readForward = true;

            /// @brief The position of the cursor inside the buffer. The index of the cursor 
            /// is the index of the char immediately after the cursor.
            /// e.g. curPos = 0; str = "abc"; => ^abc
            ///      curPos = 1; str = "abc"; => a^bc
            ///      curPos = 2; str = "abc"; => ab^c
            ///      curPos = 3; str = "abc"; => abc^
            size_t curPos = 0;

            /// @brief The smaller cursor position after a read
            size_t cMin = 0;

            /// @brief The larger cursor position after a read
            size_t cMax = 0;

            /// @brief The next token
            Token next{};

            /// @brief The previous token
            Token prev{};

            /// @brief The next line
            Line nextLine{};

            /// @brief The previous line
            Line prevLine{};
    };
}

namespace scanpp {
    //Concept so that you can pass any type of scanner into a function that takes a scanner
    template <typename T>
    concept scanner = std::derived_from<std::remove_cvref_t<T>,
        internal::scanner_base<std::remove_cvref_t<T>>
    >;
}


#endif