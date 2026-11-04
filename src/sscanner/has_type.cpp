#include "../../include/sscanner.hpp"

#include <limits>
#include <iostream>

//Update these to use base 0 to automatically differentiate between different bases eg 15, 015 (octal), 0x15, and try to get binary support as well

namespace scanpp {
    bool sscanner::hasNextChar() {
        return curPos < _size;
    }

    bool sscanner::hasNextUChar() {
        return curPos < _size;
    }

    bool sscanner::hasPrevChar() {
        return curPos > 0;
    }

    bool sscanner::hasPrevUChar() {
        return curPos > 0;
    }

    bool sscanner::hasNextInt(int base) {
        if (!next.empty()) { 
            try {
                size_t pos;
                std::stoi(next.token, &pos, base);
                return pos == next.token.size();
            } catch (...) {
                return false;
            }
        }

        if (hasNext()) {
            try {
                size_t pos;
                std::stoi(next.token, &pos, base);
                return pos == next.token.size();
            } catch (...) {
                return false;
            }
        }
        return false;
    }

    bool sscanner::hasPrevInt(int base) {
        if (!prev.empty()) { 
            try {
                size_t pos;
                std::stoi(prev.token, &pos, base);
                return pos == prev.token.size();
            } catch (...) {
                return false;
            }
        }

        if (hasPrev()) {
            try {
                size_t pos;
                std::stoi(prev.token, &pos, base);
                return pos == prev.token.size();
            } catch (...) {
                return false;
            }
        }
        return false;
    }

    bool sscanner::hasNextUInt(int base) {
        if (!next.empty()) {
            try {
                size_t pos;
                unsigned long val = std::stoul(next.token, &pos, base);
                if (val > INT_MAX) {
                    return false;
                }
                return pos == next.token.size();
            } catch (...) {
                return false;
            }
        }

        if (hasNext()) {
            try {
                size_t pos;
                unsigned long val = std::stoul(next.token, &pos, base);
                if (val > INT_MAX) {
                    return false;
                }
                return pos == next.token.size();
            } catch (...) {
                return false;
            }
        }
        return false;
    }

    bool sscanner::hasPrevUInt(int base) {
        if (!prev.empty()) {
            try {
                size_t pos;
                unsigned long val = std::stoul(prev.token, &pos, base);
                if (val > INT_MAX) {
                    return false;
                }
                return pos == prev.token.size();
            } catch (...) {
                return false;
            }
        }

        if (hasPrev()) {
            try {
                size_t pos;
                unsigned long val = std::stoul(prev.token, &pos, base);
                if (val > INT_MAX) {
                    return false;
                }
                return pos == prev.token.size();
            } catch (...) {
                return false;
            }
        }
        return false;
    }

    bool sscanner::hasNextLong(int base) {
        if (!next.empty()) { 
            try {
                size_t pos;
                std::stol(next.token, &pos, base);
                return pos == next.token.size();
            } catch (...) {
                return false;
            }
        }

        if (hasNext()) {
            try {
                std::cout << "next: " << next.token << std::endl;
                size_t pos;
                std::stol(next.token, &pos, base);
                std::cout << "pos: " << pos << std::endl;
                return pos == next.token.size();
            } catch (...) {
                return false;
            }
        }
        return false;
    }

    bool sscanner::hasPrevLong(int base) {
        if (!prev.empty()) { 
            try {
                size_t pos;
                std::stol(prev.token, &pos, base);
                return pos == prev.token.size();
            } catch (...) {
                return false;
            }
        }

        if (hasPrev()) {
            try {
                size_t pos;
                std::stol(prev.token, &pos, base);
                return pos == prev.token.size();
            } catch (...) {
                return false;
            }
        }
        return false;
    }

    bool sscanner::hasNextULong(int base) {
        if (!next.empty()) { 
            try {
                size_t pos;
                std::stoul(next.token, &pos, base);
                return true;
            } catch (...) {
                return false;
            }
        }

        if (hasNext()) {
            try {
                size_t pos;
                std::stoul(next.token, &pos, base);
                return true;
            } catch (...) {
                return false;
            }
        }
        return false;
    }

    bool sscanner::hasPrevULong(int base) {
        if (!prev.empty()) { 
            try {
                size_t pos;
                std::stoul(prev.token, &pos, base);
                return true;
            } catch (...) {
                return false;
            }
        }

        if (hasPrev()) {
            try {
                size_t pos;
                std::stoul(prev.token, &pos, base);
                return true;
            } catch (...) {
                return false;
            }
        }
        return false;
    }

    // bool sscanner::hasNextBool() {
    //     if (!next.empty()) {
    //         //return true/false whether or not the next token can be interpreted as "true" or "false", "T", "F", 1, or 0
    //         //  case insensitive

    //         std::string token = next.token;
    //         std::transform(token.begin(), token.end(), token.begin(), [](unsigned char c) { return std::towlower(c); });

    //         return (token == "T" || token == "F" || token == "1" || token == "0" || token == "true" || token == "false");
    //     }

    //     next = findNext(curPos);

    //     std::string token = next.token;
    //     std::transform(token.begin(), token.end(), token.begin(), [](unsigned char c) { return std::towlower(c); });

    //     return (token == "T" || token == "F" || token == "1" || token == "0" || token == "true" || token == "false");
    // }
}