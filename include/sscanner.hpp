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

            /// @brief returns true if there's another token that can be consumed from the back
            bool hasNext();

            /// @brief returns true if there's another token that can be consumed from the front
            bool hasPrev();

            /// @brief gets the first token in the buffer.
            /// This modifies curPos to point after the first token in the buffer.
            std::string getFirst();

            /// @brief gets the next token in the buffer
            /// @return returns the empty string if you read past the buffer
            std::string getNext();

            /// @brief gets the last token in the buffer
            /// This modifies curPos to point before the last token in the buffer.
            std::string getLast();

            /// @brief gets the previous token in the buffer
            /// @return returns the empty string if you read past the buffer
            std::string getPrev();

        private:
            /// @brief This value is either true or false.
            /// A value of true means that the scanner continue reading forwards
            /// A value of false means that scanner is reading backwards
            bool readForward = true;

            size_t tokenStart = 0;
            size_t tokenEnd = 0;

            size_t _size;
            long long curPos;
            std::string buffer;

            std::string next;
            std::string prev;
    };
}

#endif