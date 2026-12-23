#include "../../include/sscanner.hpp"

namespace scanpp {
    // internal::Token sscanner::findNext(size_t from) {
    //     internal::Token token{_size, _size};

    //     if (from >= _size) {
    //         return token;
    //     }

    //     if (std::isspace(static_cast<unsigned char>(buffer[from]))) {
    //         //Read past all that pesky whitespace to the next token
    //         while (from != _size && std::isspace(static_cast<unsigned char>(buffer[from]))) {
    //             from++;
    //         }
    //         //At the end of this loop, we are either right at the end of the buffer
    //         //  or right at the beginning of a new token
    //         //So return if we are at the end of the buffer
    //         if (from == _size) {
    //             return token;
    //         }
    //     } else {
    //         //Read to the beginning of the token if we are right in the middle of a token
    //         while (from != -1 && !std::isspace(static_cast<unsigned char>(buffer[from]))) {
    //             from--;
    //         }
    //         //At the end of this loop, we are either past the beginning of the buffer,
    //         //  or right on a piece of whitespace
    //         //So increment our position regardless so that we are within buffer boundaries
    //         //  and on a non-whitespace character
    //         from++;
    //     }

    //     token.first = from;

    //     while (from != _size && !std::isspace(static_cast<unsigned char>(buffer[from]))) {
    //         token.push_back(buffer[from]);
    //         from++;
    //     }

    //     token.last = from;

    //     //At the end of this function call, we are returning either:
    //     // an empty token whose boundaries are just the buffer size (first return)
    //     // a token (may or may not be empty) whose first is NEVER whitespace, and its last which is 
    //     //      either the buffer's size or the position AFTER its last character
    //     return token;
    // }

    internal::Token sscanner::findNext(size_t from) {
                internal::Token token{_size, _size};
                if (from >= _size) {
                    return token;
                }

                if (std::isspace(static_cast<unsigned char>(buffer[from]))) {
                    while (from != _size && std::isspace(static_cast<unsigned char>(buffer[from]))) {
                        from++;
                    }

                    if (from == _size) {
                        return token;
                    }
                } else {
                    while (from != -1 && !std::isspace(static_cast<unsigned char>(buffer[from]))) {
                        from--;
                    }
                    from++;
                }   

                token.first = from;
                while (from != _size && !std::isspace(static_cast<unsigned char>(buffer[from]))) {
                    token.push_back(buffer[from]);
                    from++;
                }
                token.last = from;

                return token;
            }

    // internal::Token sscanner::findPrev(size_t from) {
    //     internal::Token token{0, from};

    //     if (from == -1 || from == 0) {
    //         return token;
    //     }

    //     //If from >= _size, then we need to decrement
    //     from -= from >= _size;

    //     //For compatibility reasons with getNextByte() => getNext()
    //     //  if the previous byte is whitespace, we should decrement from
    //     from -= from != 0 && std::isspace(static_cast<unsigned char>(buffer[from - 1]));

    //     if (std::isspace(static_cast<unsigned char>(buffer[from]))) {
    //         //Read past all that whitespace to the end of the token;
    //         while (from != -1 && std::isspace(static_cast<unsigned char>(buffer[from]))) {
    //             from--;
    //         }

    //         //At then end of this loop, we are either past the beginning of the buffer
    //         //  or we are on a non-whitespace character
    //         //So if we are at -1, then we've reached the beginning and there is nothing "previous of the last token"
    //         if (from == -1) {
    //             return token;
    //         }
    //     } else {
    //         //Read to the end of the token's bounds
    //         while (from != _size && !std::isspace(static_cast<unsigned char>(buffer[from]))) {
    //             from++;
    //         }
    //         //At the end of this loop, we are either at the end of the buffer
    //         //  or we are on a whitespace character
    //         //So decrement regardless
    //         from--;
    //     }

    //     token.last = from + 1;

    //     while (from != -1 && !std::isspace(static_cast<unsigned char>(buffer[from]))) {
    //         token.push_back(buffer[from]);
    //         from--;
    //     }
    //     //At the end of this loop, we are either on a whitespace character,
    //     //  or past the beginning of the buffer
    //     //So increment if we are past the beginning
    //     from += from == -1 || std::isspace(static_cast<unsigned char>(buffer[from]));

    //     token.first = from;

    //     std::reverse(token.begin(), token.end());

    //     return token;
    // }

    internal::Token sscanner::findPrev(size_t from) {
                internal::Token token{0, from};

                if (from == -1 || from == 0) {
                    return token;
                }

                from -= from >= _size;
                //For compatibility reasons with getNextByte() => getNext()
                //  if the previous byte is whitespace, we should decrement from
                from -= from != 0 && std::isspace(static_cast<unsigned char>(buffer[from - 1]));

                if (std::isspace(static_cast<unsigned char>(buffer[from]))) {
                    //Read past all that whitespace to the end of the token;
                    while (from != -1 && std::isspace(static_cast<unsigned char>(buffer[from]))) {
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
                    while (from != _size && !std::isspace(static_cast<unsigned char>(buffer[from]))) {
                        from++;
                    }
                    //At the end of this loop, we are either at the end of the buffer
                    //  or we are on a whitespace character
                    //So decrement regardless
                    from--;
                }
                token.last = from + 1;

                while (from != -1 && !std::isspace(static_cast<unsigned char>(buffer[from]))) {
                    token.push_back(buffer[from]);
                    from--;
                }
                //At the end of this loop, we are either on a whitespace character,
                //  or past the beginning of the buffer
                //So increment if we are past the beginning
                from += from == -1 || std::isspace(static_cast<unsigned char>(buffer[from]));
                token.first = from;
                std::reverse(token.begin(), token.end());

                return token;
            }
}