#include "../include/scanner.hpp"

#include <iostream>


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
    scanner::scanner(const std::filesystem::path path) : file(path) {
        if (!file.is_open()) {
            std::string message("Couldn't open up the file at the specified path: ");
            message += path;
            throw message;
        }

        file.seekg(0, std::ios::end);
        _size = file.tellg();
        file.seekg(0, std::ios::beg);

        buffer.reserve(BUFFERSIZE);
    }

    const size_t scanner::size() {
        return _size;
    }

    std::string scanner::getNext() {
        if (tokenPos == -1 || tokenPos >= tokens.size() - 1) {
            size_t curPos = static_cast<size_t>(file.tellg());
            size_t bytesLeft = _size - curPos;
            size_t bytesToRead = std::min(bytesLeft, BUFFERSIZE);

            buffer.resize(bytesToRead);
            size_t bytesRead = 0;
            while (bytesRead != bytesToRead) {
                file.read(buffer.data() + bytesRead, bytesToRead - bytesRead);
                bytesRead += file.gcount();
            }
            
            split();
        }

        if (tokens.empty()) {
            if (doneReading()) {
                return "";
            } else {
                while (tokens.empty() && !doneReading()) {
                    size_t curPos = static_cast<size_t>(file.tellg());
                    size_t bytesLeft = _size - curPos;
                    size_t bytesToRead = std::min(bytesLeft, BUFFERSIZE);

                    buffer.resize(bytesToRead);
                    size_t bytesRead = 0;
                    while (bytesRead != bytesToRead) {
                        file.read(buffer.data() + bytesRead, bytesToRead - bytesRead);
                        bytesRead += file.gcount();
                    }
                    
                    split();
                }

                if (tokens.empty()) {
                    return "";
                }
            }
        }

        if (tokenPos + 1 == tokens.size() - 1) {
            //reread the file
            std::cout << "hi there\n";
            if (!accumulator.empty()) {
                std::cout << "accumulator: " << accumulator << std::endl;
                tokenPos = -1;

                size_t curPos = static_cast<size_t>(file.tellg());
                size_t bytesLeft = _size - curPos;
                size_t bytesToRead = std::min(bytesLeft, BUFFERSIZE);

                buffer.resize(bytesToRead);
                size_t bytesRead = 0;
                while (bytesRead != bytesToRead) {
                    file.read(buffer.data() + bytesRead, bytesToRead - bytesRead);
                    bytesRead += file.gcount();
                }
                
                split();
                std::cout << "tokens.size(): " << tokens.size() << std::endl;
                std::cout << "accumulator: " << accumulator << std::endl;

                // while (tokens.empty() && !doneReading()) {
                //     size_t curPos = static_cast<size_t>(file.tellg());
                //     size_t bytesLeft = _size - curPos;
                //     size_t bytesToRead = std::min(bytesLeft, BUFFERSIZE);

                //     buffer.resize(bytesToRead);
                //     size_t bytesRead = 0;
                //     while (bytesRead != bytesToRead) {
                //         file.read(buffer.data() + bytesRead, bytesToRead - bytesRead);
                //         bytesRead += file.gcount();
                //     }
                // }

                // if (tokens.empty()) {
                //     tokens.push_back(accumulator);
                //     accumulator.clear();
                // }
            }
        }

        tokenPos++;

        return tokens[tokenPos];
    }

    void scanner::split() {
        tokens.clear();
        tokenPos = -1;

        std::string token;
        for (size_t i = 0; i < buffer.size(); i++) {

            if (std::iswspace(buffer[i])) {
                if (!token.empty()) {
                    tokens.push_back(token);
                    token.clear();
                }
            } else {
                token.push_back(buffer[i]);
            }
        }

        if (!token.empty()) {
            if (std::iswspace(buffer.back()) || doneReading()) {
                tokens.push_back(token);
            } else {
                accumulator += token;
            }
        }
    }
}