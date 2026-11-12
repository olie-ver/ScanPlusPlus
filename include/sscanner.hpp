#pragma once

#ifndef SCANPP_STRING_SCANNER
#define SCANPP_STRING_SCANNER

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

            bool hasNextBool();
            bool hasPrevBool();

            std::optional<bool> getNextBool();
            std::optional<bool> getPrevBool();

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


            bool hasNextShort(int base = 0);
            bool hasPrevShort(int base = 0);

            std::optional<short> getNextShort(int base = 0);
            std::optional<short> getPrevShort(int base = 0);

            bool hasNextUShort(int base = 0);
            bool hasPrevUShort(int base = 0);

            std::optional<unsigned short> getNextUShort(int base = 0);
            std::optional<unsigned short> getPrevUShort(int base = 0);

            bool hasNextInt(int base = 0);
            bool hasPrevInt(int base = 0);

            std::optional<int> getNextInt(int base = 0);
            std::optional<int> getPrevInt(int base = 0);

            bool hasNextUInt(int base = 0);
            bool hasPrevUInt(int base = 0);

            std::optional<unsigned int> getNextUInt(int base = 0);
            std::optional<unsigned int> getPrevUInt(int base = 0);

            bool hasNextLong(int base = 0);
            bool hasPrevLong(int base = 0);

            std::optional<long> getNextLong(int base = 0);
            std::optional<long> getPrevLong(int base = 0);

            bool hasNextULong(int base = 0);
            bool hasPrevULong(int base = 0);

            std::optional<unsigned long> getNextULong(int base = 0);
            std::optional<unsigned long> getPrevULong(int base = 0);

            bool hasNextLongLong(int base = 0);
            bool hasPrevLongLong(int base = 0);

            std::optional<long long> getNextLongLong(int base = 0);
            std::optional<long long> getPrevLongLong(int base = 0);

            bool hasNextULongLong(int base = 0);
            bool hasPrevULongLong(int base = 0);

            std::optional<unsigned long long> getNextULongLong(int base = 0);
            std::optional<unsigned long long> getPrevULongLong(int base = 0);

            bool hasNextFloat();
            bool hasPrevFloat();

            std::optional<float> getNextFloat();
            std::optional<float> getPrevFloat();

            bool hasNextDouble();
            bool hasPrevDouble();

            std::optional<double> getNextDouble();
            std::optional<double> getPrevDouble();

            bool hasNextLongDouble();
            bool hasPrevLongDouble();

            std::optional<long double> getNextLongDouble();
            std::optional<long double> getPrevLongDouble();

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
                bool valid = false;
                size_t lineStart = 0;
                size_t lineEnd = 0;
                std::string line;

                constexpr void invalidate() noexcept { valid = false; line.clear(); }
            };

            Token findNext(long long from);
            Token findPrev(long long from);

            Line findNextLine(long long from);
            Line findPrevLine(long long from);

            size_t getNextLinePosition(size_t pos) const;
            size_t getPrevLinePosition(size_t pos) const;

            template <typename T, typename Parser>
            inline std::optional<T> parseToken(const std::string& token, Parser parser) {
                try {
                    size_t pos = 0;
                    T value = parser(token, &pos);

                    if (pos != token.size()) {
                        return std::nullopt;
                    }
                    return value;
                } catch (...) {
                    return std::nullopt;
                }
            }

            inline std::pair<bool, bool> isBool(std::string& token) {
                size_t size = std::min(token.size(), 6UL); //6 is the number of characters in "false"
                std::transform(token.begin(), token.begin() + size, token.begin(), [](unsigned char c) { return std::towlower(c); });

                if (token == "t" || token == "1" || token == "true") {
                    return std::make_pair<bool, bool>(true, true);
                } else if (token == "f" || token == "0" || token == "false") {
                    return std::make_pair<bool, bool>(true, false);
                }
                return std::make_pair<bool, bool>(false, false);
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