#include "../../include/sscanner.hpp"

#include <limits>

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

    bool sscanner::hasNextInt() {
        if (!next.empty()) { 
            try {
                std::stoi(next.token);
                return true;
            } catch (...) {
                return false;
            }
        }

        if (hasNext()) {
            try {
                std::stoi(next.token);
                return true;
            } catch (...) {
                return false;
            }
        }
        return false;
    }

    bool sscanner::hasPrevInt() {
        if (!prev.empty()) { 
            try {
                std::stoi(prev.token);
                return true;
            } catch (...) {
                return false;
            }
        }

        if (hasPrev()) {
            try {
                std::stoi(prev.token);
                return true;
            } catch (...) {
                return false;
            }
        }
        return false;
    }

    bool sscanner::hasNextUInt() {
        if (!next.empty()) {
            try {
                unsigned long val = std::stoul(next.token);
                if (val > INT_MAX) {
                    return false;
                }
                return true;
            } catch (...) {
                return false;
            }
        }

        if (hasNext()) {
            try {
                unsigned long val = std::stoul(next.token);
                if (val > INT_MAX) {
                    return false;
                }
                return true;
            } catch (...) {
                return false;
            }
        }
        return false;
    }

    bool sscanner::hasPrevUInt() {
        if (!prev.empty()) {
            try {
                unsigned long val = std::stoul(prev.token);
                if (val > INT_MAX) {
                    return false;
                }
                return true;
            } catch (...) {
                return false;
            }
        }

        if (hasPrev()) {
            try {
                unsigned long val = std::stoul(prev.token);
                if (val > INT_MAX) {
                    return false;
                }
                return true;
            } catch (...) {
                return false;
            }
        }
        return false;
    }

    bool sscanner::hasNextLong() {
        if (!next.empty()) { 
            try {
                std::stol(next.token);
                return true;
            } catch (...) {
                return false;
            }
        }

        if (hasNext()) {
            try {
                std::stol(next.token);
                return true;
            } catch (...) {
                return false;
            }
        }
        return false;
    }

    bool sscanner::hasPrevLong() {
        if (!prev.empty()) { 
            try {
                std::stol(prev.token);
                return true;
            } catch (...) {
                return false;
            }
        }

        if (hasPrev()) {
            try {
                std::stol(prev.token);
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