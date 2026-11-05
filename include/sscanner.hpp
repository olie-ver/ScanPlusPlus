#pragma once

#ifndef SCANPP_STRING_SCANNER
#define SCANPP_STRING_SCANNER

#include <string>

namespace scanpp {
    /// @brief A string scanner class
    class sscanner {
        public:
            /// @brief Constructor 
            sscanner(std::string_view view);

            /// @brief Consstructor for std::array<char>
            template <size_t T>
            inline sscanner(std::array<char, T> view) : tokenStart(0), tokenEnd(0), _size(T), curPos(0), buffer(std::begin(view), std::end(view)) {};

            /// @brief Allows you to randomly access the buffer.
            ///     Does not allow you to seek outside buffer boundaries
            void seekg(long long pos);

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

            std::string getNextLine();
            std::string getPrevLine();

            bool hasNextBool();
            bool hasPrevBool();

            bool getNextBool();
            bool getPrevBool();

            bool hasNextChar();
            bool hasPrevChar();

            char getNextChar();
            char getPrevChar();

            bool hasNextUChar();
            bool hasPrevUChar();

            unsigned char getNextUChar();
            unsigned char getPrevUChar();

            bool hasNextShort(int base = 0);
            bool hasPrevShort(int base = 0);

            bool getNextShort(int base = 0);
            bool getPrevShort(int base = 0);

            bool hasNextUShort(int base = 0);
            bool hasPrevUShort(int base = 0);

            bool getNextUShort(int base = 0);
            bool getPrevUShort(int base = 0);

            bool hasNextInt(int base = 0);
            bool hasPrevInt(int base = 0);

            bool getNextInt(int base = 0);
            bool getPrevInt(int base = 0);

            bool hasNextUInt(int base = 0);
            bool hasPrevUInt(int base = 0);

            bool getNextUInt(int base = 0);
            bool getPrevUInt(int base = 0);

            bool hasNextLong(int base = 0);
            bool hasPrevLong(int base = 0);

            bool getNextLong(int base = 0);
            bool getPrevLong(int base = 0);

            bool hasNextULong(int base = 0);
            bool hasPrevULong(int base = 0);

            bool getNextULong(int base = 0);
            bool getPrevULong(int base = 0);

            bool hasNextLongLong(int base = 0);
            bool hasPrevLongLong(int base = 0);

            bool getNextLongLong(int base = 0);
            bool getPrevLongLong(int base = 0);

            bool hasNextULongLong(int base = 0);
            bool hasPrevULongLong(int base = 0);

            bool getNextULongLong(int base = 0);
            bool getPrevULongLong(int base = 0);

            bool hasNextFloat();
            bool hasPrevFloat();

            bool getNextFloat();
            bool getPrevFloat();

            bool hasNextDouble();
            bool hasPrevDouble();

            bool getNextDouble();
            bool getPrevDouble();

            bool hasNextLongDouble();
            bool hasPrevLongDouble();

            bool getNextLongDouble();
            bool getPrevLongDouble();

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
            struct Token {
                size_t tokenStart;
                size_t tokenEnd;
                std::string token;

                constexpr bool empty() noexcept { return token.empty(); }

                constexpr void clear() noexcept { token.clear(); }
            };

            struct Line {
                size_t lineStart;
                size_t lineEnd;
                bool valid;

                constexpr bool empty() noexcept { return valid; }
                constexpr void clear() noexcept { valid = false; }
            };

            Token findNext(long long from);
            Token findPrev(long long from);

            Line findNextLine(long long from);
            Line findPrevLine(long long from);

            template <typename T, typename Parser>
            inline std::optional<T> parseToken(const std::string& token, int base, Parser parser) {
                try {
                    size_t pos = 0;
                    T value = parser(token, &pos, base);

                    if (pos != token.size()) {
                        return std::nullopt;
                    }
                    return value;
                } catch (...) {
                    return std::nullopt;
                }
            }

            /// @brief This value is either true or false.
            /// A value of true means that the scanner continue reading forwards
            /// A value of false means that scanner is reading backwards
            bool readForward = true;

            size_t tokenStart = 0;
            size_t tokenEnd = 0;

            size_t _size;
            long long curPos;
            std::string buffer;

            Token next;
            Token prev;

            Line nextLine;
            Line prevLine;
    };
}

#endif