#include "../../include/sscanner.hpp"

#include <limits.h>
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

    bool sscanner::hasNextBool() {
        if (!next.empty()) {
            //return true/false whether or not the next token can be interpreted as "true" or "false", "T", "F", 1, or 0
            //  case insensitive

            std::string token = next.token;
            size_t size = std::min(token.size(), 6UL); //6 is the number of characters in "false"
            std::transform(token.begin(), token.begin() + size, token.begin(), [](unsigned char c) { return std::towlower(c); });

            return (token == "t" || token == "f" || token == "1" || token == "0" || token == "true" || token == "false");
        }

        if (hasNext()) {
            std::string token = next.token;
            size_t size = std::min(token.size(), 6UL); //6 is the number of characters in "false"
            std::transform(token.begin(), token.begin() + size, token.begin(), [](unsigned char c) { return std::towlower(c); });

            return (token == "t" || token == "f" || token == "1" || token == "0" || token == "true" || token == "false");
        }

        return false;
    }

    bool sscanner::hasPrevBool() {
        if (!prev.empty()) {
            //return true/false whether or not the next token can be interpreted as "true" or "false", "T", "F", 1, or 0
            //  case insensitive

            std::string token = prev.token;
            size_t size = std::min(token.size(), 6UL); //6 is the number of characters in "false"
            std::transform(token.begin(), token.begin() + size, token.begin(), [](unsigned char c) { return std::towlower(c); });

            return (token == "t" || token == "f" || token == "1" || token == "0" || token == "true" || token == "false");
        }

        if (hasPrev()) {
            std::string token = prev.token;
            size_t size = std::min(token.size(), 6UL); //6 is the number of characters in "false"
            std::transform(token.begin(), token.begin() + size, token.begin(), [](unsigned char c) { return std::towlower(c); });

            return (token == "t" || token == "f" || token == "1" || token == "0" || token == "true" || token == "false");
        }

        return false;
    }

    bool sscanner::hasNextShort(int base) {
        if (!next.empty()) {
            try {
                size_t pos;
                int val = std::stoi(next.token, &pos, base);
                if (val > SHRT_MAX || val < SHRT_MIN) {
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
                int val = std::stoi(next.token, &pos, base);
                if (val > SHRT_MAX || val < SHRT_MIN) {
                    return false;
                }
                return pos == next.token.size();
            } catch (...) {
                return false;
            }
        }
        return false;
    }

    bool sscanner::hasPrevShort(int base) {
        if (!prev.empty()) {
            try {
                size_t pos;
                int val = std::stoi(prev.token, &pos, base);
                if (val > SHRT_MAX || val < SHRT_MIN) {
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
                int val = std::stoi(prev.token, &pos, base);
                if (val > SHRT_MAX || val < SHRT_MIN) {
                    return false;
                }
                return pos == prev.token.size();
            } catch (...) {
                return false;
            }
        }
        return false;
    }

    bool sscanner::hasNextUShort(int base) {
        if (!next.empty()) {
            try {
                size_t pos;
                int val = std::stoi(next.token, &pos, base);
                if (val > USHRT_MAX || val < 0) {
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
                int val = std::stoi(next.token, &pos, base);
                if (val > USHRT_MAX || val < 0) {
                    return false;
                }
                return pos == next.token.size();
            } catch (...) {
                return false;
            }
        }
        return false;
    }

    bool sscanner::hasPrevUShort(int base) {
        if (!prev.empty()) {
            try {
                size_t pos;
                int val = std::stoi(prev.token, &pos, base);
                if (val > USHRT_MAX || val < 0) {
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
                int val = std::stoi(prev.token, &pos, base);
                if (val > USHRT_MAX || val < 0) {
                    return false;
                }
                return pos == prev.token.size();
            } catch (...) {
                return false;
            }
        }
        return false;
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
                int i = std::stoi(prev.token, &pos, base);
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
                size_t pos;
                std::stol(next.token, &pos, base);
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
            if (next.token.starts_with('-')) {
                return false;
            }
            try {
                size_t pos;
                std::stoul(next.token, &pos, base);
                return pos == next.token.size();
            } catch (...) {
                return false;
            }
        }

        if (hasNext()) {
            if (next.token.starts_with('-')) {
                return false;
            }
            try {
                size_t pos;
                std::stoul(next.token, &pos, base);
                return pos == next.token.size();
            } catch (...) {
                return false;
            }
        }
        return false;
    }

    bool sscanner::hasPrevULong(int base) {
        if (!prev.empty()) {
            if (prev.token.starts_with('-')) {
                return false;
            }
            try {
                size_t pos;
                std::stoul(prev.token, &pos, base);
                return pos == prev.token.size();
            } catch (...) {
                return false;
            }
        }

        if (hasPrev()) {
            if (prev.token.starts_with('-')) {
                return false;
            }
            try {
                size_t pos;
                std::stoul(prev.token, &pos, base);
                return pos == prev.token.size();
            } catch (...) {
                return false;
            }
        }
        return false;
    }

    bool sscanner::hasNextLongLong(int base) {
        if (!next.empty()) { 
            try {
                size_t pos;
                std::stoll(next.token, &pos, base);
                return pos == next.token.size();
            } catch (...) {
                return false;
            }
        }

        if (hasNext()) {
            try {
                size_t pos;
                std::stoll(next.token, &pos, base);
                return pos == next.token.size();
            } catch (...) {
                return false;
            }
        }
        return false;
    }

    bool sscanner::hasPrevLongLong(int base) {
        if (!prev.empty()) { 
            try {
                size_t pos;
                std::stoll(prev.token, &pos, base);
                return pos == prev.token.size();
            } catch (...) {
                return false;
            }
        }

        if (hasPrev()) {
            try {
                size_t pos;
                std::stoll(prev.token, &pos, base);
                return pos == prev.token.size();
            } catch (...) {
                return false;
            }
        }
        return false;
    }

    bool sscanner::hasNextULongLong(int base) {
        if (!next.empty()) { 
            if (next.token.starts_with('-')) {
                return false;
            }
            try {
                size_t pos;
                std::stoull(next.token, &pos, base);
                return pos == next.token.size();
            } catch (...) {
                return false;
            }
        }

        if (hasNext()) {
            if (next.token.starts_with('-')) {
                return false;
            }
            try {
                size_t pos;
                std::stoull(next.token, &pos, base);
                return pos == next.token.size();
            } catch (...) {
                return false;
            }
        }
        return false;
    }

    bool sscanner::hasPrevULongLong(int base) {
        if (!prev.empty()) {
            if (prev.token.starts_with('-')) {
                return false;
            }
            try {
                size_t pos;
                std::stoull(prev.token, &pos, base);
                return pos == prev.token.size();
            } catch (...) {
                return false;
            }
        }

        if (hasPrev()) {
            if (prev.token.starts_with('-')) {
                return false;
            }
            try {
                size_t pos;
                std::stoul(prev.token, &pos, base);
                return pos == prev.token.size();
            } catch (...) {
                return false;
            }
        }
        return false;
    }

    bool sscanner::hasNextFloat() {
        if (!next.empty()) {
            try {
                size_t pos;
                std::stof(next.token, &pos);
                return pos == next.token.size();
            } catch (...) {
                return false;
            }
        }

        if (hasNext()) {
            try {
                size_t pos;
                std::stof(next.token, &pos);
                return pos == next.token.size();
            } catch (...) {
                return false;
            }
        }
        return false;
    }

    bool sscanner::hasPrevFloat() {
        if (!prev.empty()) {
            try {
                size_t pos;
                std::stof(prev.token, &pos);
                return pos == prev.token.size();
            } catch (...) {
                return false;
            }
        }

        if (hasPrev()) {
            try {
                size_t pos;
                std::stof(prev.token, &pos);
                return pos == prev.token.size();
            } catch (...) {
                return false;
            }
        }
        return false;
    }

    bool sscanner::hasNextDouble() {
        if (!next.empty()) {
            try {
                size_t pos;
                std::stod(next.token, &pos);
                return pos == next.token.size();
            } catch (...) {
                return false;
            }
        }

        if (hasNext()) {
            try {
                size_t pos;
                std::stod(next.token, &pos);
                return pos == next.token.size();
            } catch (...) {
                return false;
            }
        }
        return false;
    }

    bool sscanner::hasPrevDouble() {
        if (!prev.empty()) {
            try {
                size_t pos;
                std::stod(prev.token, &pos);
                return pos == prev.token.size();
            } catch (...) {
                return false;
            }
        }

        if (hasPrev()) {
            try {
                size_t pos;
                std::stod(prev.token, &pos);
                return pos == prev.token.size();
            } catch (...) {
                return false;
            }
        }
        return false;
    }

    bool sscanner::hasNextLongDouble() {
        if (!next.empty()) {
            try {
                size_t pos;
                std::stold(next.token, &pos);
                return pos == next.token.size();
            } catch (...) {
                return false;
            }
        }

        if (hasNext()) {
            try {
                size_t pos;
                std::stold(next.token, &pos);
                return pos == next.token.size();
            } catch (...) {
                return false;
            }
        }
        return false;
    }

    bool sscanner::hasPrevLongDouble() {
        if (!prev.empty()) {
            try {
                size_t pos;
                std::stold(prev.token, &pos);
                return pos == prev.token.size();
            } catch (...) {
                return false;
            }
        }

        if (hasPrev()) {
            try {
                size_t pos;
                std::stold(prev.token, &pos);
                return pos == prev.token.size();
            } catch (...) {
                return false;
            }
        }
        return false;
    }
}