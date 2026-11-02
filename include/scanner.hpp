#pragma once

#ifndef SCANPP_FILE_SCANNER
#define SCANPP_FILE_SCANNER

#define BUFFERSIZE 1024UL

#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

/*

This file scanner allows you to read forward and backwards either by token or by line
and navigate through the file arbitrarily. Basically a better ifstream

Planned interface:
Constructor: takes in a file path

size() to get size of file
getFirst() to get the first token in the buffer
getLast() to get the last token in the buffer
getNext() to get the next token in the buffer
getPrev() to get the prev token in the buffer
getNextLine() to get the next line. Moves tokenPos to the last token in the line
getPrevLine() to get the previous line. Moves tokenPos to the first token in the line
seekg() to seek to an arbitrary position in the file. Invalidates buffer, token vector, tokenPos

*/

//Need to handle reading between boundaries

/*
    charac|ters more characters (need to read in one direction)
    chara|c|ters more characters (need to read in both directions)
*/

/*

Cases when reading between boundaries:
Read the beginning of one token, need to read the end of it
Read the end of one token, need to read the beginning of it
Read the middle of one token, need to read the beginning and the end of it

*/

/*

A token ends on the right when whitespace or EOF is encountered: " hi%EOF", " hi "
A token ends on the left when whitespaace or BOF is encountered: "BOF%hi ", " hi "

*/

namespace scanpp {
    class scanner {
        public:
            scanner(const std::filesystem::path path);

            const size_t size();

            std::string getNext();

        private:
            void split();

            inline bool doneReading() {
                return file.tellg() == _size || file.eof();
            }

            std::ifstream file;
            std::string buffer;
            std::string accumulator;
            std::vector<std::string> tokens;

            size_t tokenPos = -1;
            size_t _size;
    };
}

#endif