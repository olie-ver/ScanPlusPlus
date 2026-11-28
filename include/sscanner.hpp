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
            void seekg(long long pos, std::ios::seekdir dir = std::ios::cur);

            /// @brief Gets the current position of the buffer
            size_t tellg();

            /// @brief gets the size of the underlying contents
            size_t size();

            /// @brief Allows you to change the contents of the sscanner
            void swap(std::string_view view);

            /// @brief returns true if there's another token that can be consumed from the back
            bool hasNext();

            /// @brief returns true if there's another token that can be consumed from the front
            bool hasPrev();

            bool hasNextLine();
            bool hasPrevLine();

            std::string getFirstLine();
            std::string getNextLine();
            std::string getPrevLine();
            std::string getLastLine();

            template <typename T>
            requires requires (T val) { std::is_fundamental_v<T>; }
            inline bool nextIs(size_t base = 0) {
                if (!hasNext()) {
                    return false;
                }

                return internal::getAs<T>(next.token, base).has_value();
            }

            template <typename T>
            requires requires (T val) { std::is_fundamental_v<T>; }
            inline bool prevIs(size_t base = 0) {
                if (!hasPrev()) {
                    return false;
                }

                return internal::getAs<T>(prev.token, base).has_value();
            }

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

            bool hasFirstChar();
            bool hasNextChar();
            bool hasPrevChar();
            bool hasLastChar();

            std::optional<char> getFirstChar();
            std::optional<char> getNextChar();
            std::optional<char> getPrevChar();
            std::optional<char> getLastChar();

            bool hasFirstUChar();
            bool hasNextUChar();
            bool hasPrevUChar();
            bool hasLastUChar();

            std::optional<unsigned char> getFirstUChar();
            std::optional<unsigned char> getNextUChar();
            std::optional<unsigned char> getPrevUChar();
            std::optional<unsigned char> getLastUChar();

            /// @brief gets the first token in the buffer.
            /// This modifies curPos to point after the first token in the buffer.
            std::string getFirst();

            std::string peekFirst();

            /// @brief gets the next token in the buffer
            /// @return returns the empty string if you read past the buffer
            std::string getNext();

            std::string peekNext();

            /// @brief gets the last token in the buffer
            /// This modifies curPos to point before the last token in the buffer.
            std::string getLast();

            std::string peekLast();

            /// @brief gets the previous token in the buffer
            /// @return returns the empty string if you read past the buffer
            std::string getPrev();

            std::string peekPrev();

        private:
            internal::Token findNext(long long from);
            internal::Token findPrev(long long from);

            internal::Line findNextLine(long long from);
            internal::Line findPrevLine(long long from);

            size_t getNextLinePosition(size_t pos) const;
            size_t getPrevLinePosition(size_t pos) const;

            /// @brief This value is either true or false.
            /// A value of true means that the scanner continue reading forwards
            /// A value of false means that scanner is reading backwards
            bool readForward = true;

            size_t tokenStart = 0;
            size_t tokenEnd = 0;

            size_t _size;
            long long curPos;
            std::string buffer;

            internal::Token next;
            internal::Token prev;

            internal::Line nextLine;
            internal::Line prevLine;
    };
}

#endif