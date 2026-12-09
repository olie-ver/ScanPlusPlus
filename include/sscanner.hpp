#pragma once

#ifndef SCANPP_STRING_SCANNER_H
#define SCANPP_STRING_SCANNER_H

#include "internal/data_structs.hpp"
#include "internal/check_type.hpp"

#include <string>
#include <ios>

namespace scanpp {
    /// @brief A string scanner class
    class sscanner {
        public:
            /// @brief Constructor 
            sscanner(std::string_view view);

            /// @brief Consstructor for std::array<char>
            template <size_t T>
            inline sscanner(std::array<char, T> view) : tokenStart(0), tokenEnd(0), _size(T), curPos(0),
                buffer(view.begin(), view.end()), readForward(true) {};

            /// @brief Allows you to randomly access the buffer.
            ///     Does not allow you to seek outside buffer boundaries
            // void seekg(long long pos, std::ios::seekdir dir = std::ios::cur);

            /// @brief Allows you to seek within the buffer.
            ///     Clamps out of boundary positions to within the buffer
            /// @param pos the position in the buffer
            void seekg(std::streampos pos);

            /// @brief Allows you to seek within the buffer.
            ///     Clamps out of boundary positions to within the buffer
            /// @param off the offset of how much you want to move in
            /// @param dir the direction within the buffer
            void seekg(std::streamoff off, std::ios::seekdir dir);

            /// @brief Gets the current position of the buffer
            std::streampos tellg() const;

            /// @brief gets the size of the underlying contents
            size_t size() const;

            /// @brief Allows you to change the contents of the sscanner
            void swap(std::string_view view);

            /// @brief returns true if there's another token ahead of the current position
            bool hasNext();

            /// @brief returns true if there's another token before the current position
            bool hasPrev();

            /// @brief Returns true if there's another line ahead of the current position
            bool hasNextLine();

            /// @brief Returns true if there's another line before the current position
            bool hasPrevLine();

            /// @brief Gets the first line in the buffer. Returns "" if there's not a first line
            std::string getFirstLine();

            /// @brief Gets the next line in the buffer. Returns "" if there's not another line
            std::string getNextLine();

            /// @brief Gets the previous line in the buffer. Returns "" if there's not a previous line
            std::string getPrevLine();

            /// @brief Gets the last line in the buffer. Returns "" if there's not a last line
            std::string getLastLine();


            /// @brief Checks if the next token is of the passed in type
            /// @tparam T the type that you want to check for. Must be a primitive type excluding char and unsigned char
            /// @param base the base of the type you want to check for. Has no effect if the type does not allow bases such as floats and bools
            /// @return true if the next token can be interpreted as the asked type
            template <typename T>
            requires requires (T val) { std::is_fundamental_v<T>; }
            inline bool nextIs(size_t base = 0) {
                if (!hasNext()) {
                    return false;
                }

                return internal::getAs<T>(next.token, base).has_value();
            }

            /// @brief Checks if the prev token is of the passed in type
            /// @tparam T the type that you want to check for. Must be a primitive type excluding char and unsigned char
            /// @param base the base of the type you want to check for. Has no effect if the type does not allow bases such as floats and bools
            /// @return true if the prev token can be interpreted as the asked type
            template <typename T>
            requires requires (T val) { std::is_fundamental_v<T>; }
            inline bool prevIs(size_t base = 0) {
                if (!hasPrev()) {
                    return false;
                }

                return internal::getAs<T>(prev.token, base).has_value();
            }

            /// @brief Gets the next token as the passed in type
            /// @tparam T the type that you want to check for. Must be a primitive type excluding char and unsigned char
            /// @param base the base of the type you want to check for. Has no effect if the type does not allow bases such as floats and bools
            /// @return an optional containing the value if the next token is that passed in type, std::nullopt otherwise
            template <typename T>
            requires requires (T val) { std::is_fundamental_v<T>; }
            inline std::optional<T> getNextAs(size_t base = 0) {
                if (!hasNext()) {
                    return std::nullopt;
                }

                curPos = next.tokenEnd;
                tokenEnd = next.tokenEnd;
                tokenStart = next.tokenStart;

                std::optional<T> val = internal::getAs<T>(next.token, base);

                next.clear();
                prev.clear();

                return val;
            }

            /// @brief Gets the prev token as the passed in type
            /// @tparam T the type that you want to check for. Must be a primitive type excluding char and unsigned char
            /// @param base the base of the type you want to check for. Has no effect if the type does not allow bases such as floats and bools
            /// @return an optional containing the value if the prev token is that passed in type, std::nullopt otherwise
            template <typename T>
            requires requires (T val) { std::is_fundamental_v<T>; }
            inline std::optional<T> getPrevAs(size_t base = 0) {
                if (!hasPrev()) {
                    return std::nullopt;
                }

                curPos = prev.tokenStart;
                tokenStart = prev.tokenStart;
                tokenEnd = prev.tokenEnd;

                std::optional<T> val = internal::getAs<T>(prev.token, base);

                next.clear();
                prev.clear();

                return val;
            }

            /// @brief checks if there's another byte in the buffer
            bool hasNextByte();

            /// @brief checks if there's a previous byte in the buffer
            bool hasPrevByte();

            /// @brief returns the next byte if there is one
            std::optional<std::byte> getNextByte();

            /// @brief returns the previous byte if there is one
            std::optional<std::byte> getPrevByte();

            /// @brief gets the first token in the buffer.
            /// This modifies curPos to point after the first token in the buffer.
            std::string getFirst();

            /// @brief gets the first token in the buffer.
            /// This does not modify the position in the buffer
            std::string peekFirst();

            /// @brief gets the next token in the buffer
            /// @return returns the empty string if you read past the buffer
            std::string getNext();

            /// @brief gets the next token in the buffer.
            /// This does not modify the position in the buffer
            std::string peekNext();

            /// @brief gets the last token in the buffer
            /// This modifies curPos to point before the last token in the buffer.
            std::string getLast();

            /// @brief gets the last token in the buffer.
            /// This does not modify the position in the buffer
            std::string peekLast();

            /// @brief gets the previous token in the buffer
            /// @return returns the empty string if you read past the buffer
            std::string getPrev();

            /// @brief gets the previous token in the buffer.
            /// This does not modify the position in the buffer
            std::string peekPrev();

        private:
            /// @brief Finds the next token from a given offset
            /// if 'from' is inside of a token, it will return that whole token
            internal::Token findNext(long long from);

            /// @brief Finds the prev token from a given offset
            /// if 'from' is inside of a token, it will return that whole token
            internal::Token findPrev(long long from);

            /// @brief Finds the next line from a given offset
            /// if 'from' is inside of a line, it will return that whole line
            internal::Line findNextLine(long long from);

            /// @brief Finds the prev line from a given offset
            /// if 'from' is inside of a line, it will return that whole line
            internal::Line findPrevLine(long long from);

            size_t getNextLinePosition(size_t pos) const;
            size_t getPrevLinePosition(size_t pos) const;

            /// @brief This value is either true or false.
            /// A value of true means that the scanner continue reading forwards
            /// A value of false means that scanner is reading backwards
            bool readForward;

            size_t _size;

            size_t tokenStart;
            size_t tokenEnd;

            long long curPos;
            std::string buffer;

            internal::Token next;
            internal::Token prev;

            internal::Line nextLine;
            internal::Line prevLine;
    };
}

#endif