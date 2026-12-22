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
                    curPos = _size;
                    cMax = _size;
                    cMin = _size;
                    return std::nullopt;
                }

                readForward = true;

                curPos = next.last;
                cMax = next.last;
                cMin = next.first;

                std::optional<T> val = internal::getAs<T>(next.token, base);

                clearCache();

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
                    curPos = 0;
                    cMin = 0;
                    cMax = 0;
                    return std::nullopt;
                }

                readForward = false;

                curPos = prev.first;
                cMin = prev.first;
                cMax = prev.last;

                std::optional<T> val = internal::getAs<T>(prev.token, base);

                clearCache();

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

            /// @brief returns true if there's another token ahead of the current position
            bool hasNext();

            /// @brief gets the next token in the buffer
            /// @return returns the empty string if you read past the buffer
            /// Consumes up to the last non-whitespace character in the next token
            std::string getNext();

            /// @brief gets the next token in the buffer.
            /// This does not modify the position in the buffer
            std::string peekNext();
            
            /// @brief returns true if there's another token before the current position
            bool hasPrev();

            /// @brief gets the previous token in the buffer
            /// @return returns the empty string if you read past the buffer
            /// Consumes up to the first non-whitespace character in the previous token
            std::string getPrev();

            /// @brief gets the previous token in the buffer.
            /// This does not modify the position in the buffer
            std::string peekPrev();

            /// @brief Gets the next line in the buffer. Returns "" if there's not another line or if the next line is empty
            /// Consumes up to the last character in the line, either '\n' or the last character in the buffer
            /// But does not return any newline or carriage return characters.
            /// This does not modify the position in the buffer
            std::string peekNextLine();

            /// @brief Gets the next line in the buffer. Returns "" if there's not a previous line or if the prev line is empty
            /// Consumes up to the last character in the line, either '\n' or the last character in the buffer
            /// But does not return any newline or carriage return characters.
            /// This does not modify the position in the buffer
            std::string peekPrevLine();

            /// @brief Returns true if there's another line ahead of the current position
            bool hasNextLine();

            /// @brief Returns true if there's another line before the current position
            bool hasPrevLine();

            /// @brief Gets the next line in the buffer. Returns "" if there's not another line or if the next line is empty
            /// Consumes up to the last character in the line, either '\n' or the last character in the buffer
            /// But does not return any newline or carriage return characters
            std::string getNextLine();

            /// @brief Gets the previous line in the buffer. Returns "" if there's not a previous line or if the prev line is empty
            /// Consumes up to the last character in the line, either '\r' or the first character in the buffer
            /// But does not return any newline or carriage return characters
            std::string getPrevLine();

        private:
            /// @brief Finds the next token from a given offset
            /// if 'from' is inside of a token, it will return that whole token
            internal::Token findNext(size_t from);

            /// @brief Finds the prev token from a given offset
            /// if 'from' is inside of a token, it will return that whole token
            internal::Token findPrev(size_t from);

            /// @brief Finds the next line from a given offset
            /// if 'from' is inside of a line, it will return that whole line
            internal::Line findNextLine(size_t from);

            /// @brief Finds the prev line from a given offset
            /// if 'from' is inside of a line, it will return that whole line
            internal::Line findPrevLine(size_t from);

            /// @brief Clears the cache for tokens, lines, and values
            void clearCache();

            /// @brief This value is either true or false.
            /// A value of true means that the scanner continue reading forwards
            /// A value of false means that scanner is reading backwards
            bool readForward;

            size_t _size;

            /// @brief The smaller cursor position after a read
            size_t cMin;
            
            /// @brief The larger cursor position after a read
            size_t cMax;

            /// @brief The position of the cursor inside the buffer. The index of the cursor 
            /// is the index of the char immediately after the cursor.
            /// e.g. curPos = 0; str = "abc"; => ^abc
            ///      curPos = 1; str = "abc"; => a^bc
            ///      curPos = 2; str = "abc"; => ab^c
            ///      curPos = 3; str = "abc"; => abc^
            size_t curPos;

            /// @brief The buffer containing our string
            std::string buffer;

            /// @brief The next token
            internal::Token next;

            /// @brief The previous token
            internal::Token prev;

            /// @brief The next line
            internal::Line nextLine;

            /// @brief The previous line
            internal::Line prevLine;
    };
}

#endif