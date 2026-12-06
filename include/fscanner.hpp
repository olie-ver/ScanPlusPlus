#pragma once

#ifndef SCANPP_FILE_SCANNER_H
#define SCANPP_FILE_SCANNER_H

#include "internal/data_structs.hpp"

#include <filesystem>
#include <fstream>
#include <string>
#include <ios>

namespace scanpp {
    class fscanner {
        public:
            fscanner(std::filesystem::path path);

            void seekg(long long pos, std::ios::seekdir dir = std::ios::cur);

            size_t tellg();

            size_t size();

            void swap(std::filesystem::path path);
            void close();

            bool hasNext();
            bool hasPrev();

            bool hasNextLine();
            bool hasPrevLine();

            std::string getFirstLine();
            std::string getNextLine();
            std::string getPrevLine();
            std::string getLastLine();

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

            std::string getFirst();

            std::string peekFirst();

            std::string getNext();

            std::string peekNext();

            std::string getLast();

            std::string peekLast();

            std::string getPrev();

            std::string peekPrev();

        private:
            internal::Token findNext(long long from);
            internal::Token findPrev(long long from);

            internal::Line findNextLine(long long from);
            internal::Line findPrevLine(long long from);

            size_t getNextLinePosition(size_t pos) const;
            size_t getPrevLinePosition(size_t pos) const;

            inline static const size_t BUFFERSIZE = 1024;

            bool readForward;

            /// @brief The size of the file
            size_t _size;
            
            /// @brief Where we are in the file
            size_t curPos;
            
            /// @brief Where we are in the buffer
            long long bufferPos; //because the buffers are 1024 bytes, a long long is fine to use (don't need size_t)

            size_t tokenStart;
            size_t tokenEnd;

            std::ifstream file;

            std::string before;
            std::string current;
            std::string after;

            internal::Token next;
            internal::Token prev;

            internal::Line nextLine;
            internal::Line prevLine;
    };
}

#endif