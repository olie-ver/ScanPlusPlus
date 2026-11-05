#include "../../include/sscanner.hpp"

#include <limits.h>

#include <iostream>

namespace scanpp {
    bool sscanner::hasNextChar() {
        return curPos + 1 < _size;
    }

    bool sscanner::hasNextUChar() {
        return curPos + 1 < _size;
    }

    bool sscanner::hasPrevChar() {
        return curPos - 1 >= 0;
    }

    bool sscanner::hasPrevUChar() {
        return curPos - 1 >= 0;
    }

    bool sscanner::hasNextBool() {
        if (!hasNext()) {
            return false;
        }

        std::string token = next.token;
        size_t size = std::min(token.size(), 6UL); //6 is the number of characters in "false"
        std::transform(token.begin(), token.begin() + size, token.begin(), [](unsigned char c) { return std::towlower(c); });

        return (token == "t" || token == "f" || token == "1" || token == "0" || token == "true" || token == "false");
    }

    bool sscanner::hasPrevBool() {
        if (!hasPrev()) {
            return false;
        }

        std::string token = prev.token;
        size_t size = std::min(token.size(), 6UL); //6 is the number of characters in "false"
        std::transform(token.begin(), token.begin() + size, token.begin(), [](unsigned char c) { return std::towlower(c); });

        return (token == "t" || token == "f" || token == "1" || token == "0" || token == "true" || token == "false");
    }

    bool sscanner::hasNextShort(int base) {
        if (!hasNext()) {
            return false;
        }

        std::optional<int> val = parseToken<int>(next.token, base, [](const auto& str, size_t* pos, int base) {
            return std::stoul(str, pos, base);
        });

        return val != std::nullopt && *val <= SHRT_MAX && *val >= SHRT_MIN;
    }

    bool sscanner::hasPrevShort(int base) {
        if (!hasPrev()) {
            return false;
        }

        std::optional<int> val = parseToken<int>(prev.token, base, [](const auto& str, size_t* pos, int base) {
            return std::stoul(str, pos, base);
        });

        return val != std::nullopt && *val <= SHRT_MAX && *val >= SHRT_MIN;
    }

    bool sscanner::hasNextUShort(int base) {
        if (!hasNext()) {
            return false;
        }

        std::optional<unsigned long> val = parseToken<unsigned long>(next.token, base, [](const auto& str, size_t* pos, int base) {
            return std::stoul(str, pos, base);
        });

        return val != std::nullopt && *val <= USHRT_MAX;
    }

    bool sscanner::hasPrevUShort(int base) {
        if (!hasPrev()) {
            return false;
        }

        std::optional<unsigned long> val = parseToken<unsigned long>(prev.token, base, [](const auto& str, size_t* pos, int base) {
            return std::stoul(str, pos, base);
        });

        return val != std::nullopt && *val <= USHRT_MAX;
    }

    bool sscanner::hasNextInt(int base) {
        if (!hasNext()) {
            return false;
        }

        std::optional<int> val = parseToken<int>(next.token, base, [](const auto& str, size_t* pos, int base) {
            return std::stoi(str, pos, base);
        });

        return val != std::nullopt;
    }

    bool sscanner::hasPrevInt(int base) {
        if (!hasPrev()) {
            return false;
        }

        std::optional<int> val = parseToken<int>(prev.token, base, [](const auto& str, size_t* pos, int base) {
            return std::stoi(str, pos, base);
        });

        return val != std::nullopt;
    }

    bool sscanner::hasNextUInt(int base) {
        if (!hasNext()) {
            return false;
        }

        std::optional<unsigned long> val = parseToken<unsigned long>(next.token, base, [](const auto& str, size_t* pos, int base) {
            return std::stoul(str, pos, base);
        });

        if (val == std::nullopt) {
            return false;
        }

        return *val <= UINT_MAX;
    }

    bool sscanner::hasPrevUInt(int base) {
        if (!hasPrev()) {
            return false;
        }

        std::optional<unsigned long> val = parseToken<unsigned long>(prev.token, base, [](const auto& str, size_t* pos, int base) {
            return std::stoul(str, pos, base);
        });

        if (val == std::nullopt) {
            return false;
        }

        return *val <= UINT_MAX;
    }

    bool sscanner::hasNextLong(int base) {
        if (!hasNext()) {
            return false;
        }

        std::optional<long> val = parseToken<long>(next.token, base, [](const auto& str, size_t* pos, int base) {
            return std::stol(str, pos, base);
        });

        return val != std::nullopt;
    }

    bool sscanner::hasPrevLong(int base) {
        if (!hasPrev()) {
            return false;
        }

        std::optional<long> val = parseToken<long>(prev.token, base, [](const auto& str, size_t* pos, int base) {
            return std::stol(str, pos, base);
        });

        return val != std::nullopt;
    }

    bool sscanner::hasNextULong(int base) {
        if (!hasNext()) {
            return false;
        }

        if (next.token.starts_with('-')) {
            return false;
        }

        std::optional<unsigned long> val = parseToken<unsigned long>(next.token, base, [](const auto& str, size_t* pos, int base) {
            return std::stoul(str, pos, base);
        });

        return val != std::nullopt;
    }

    bool sscanner::hasPrevULong(int base) {
        if (!hasPrev()) {
            return false;
        }

        if (prev.token.starts_with('-')) {
            return false;
        }

        std::optional<unsigned long> val = parseToken<unsigned long>(prev.token, base, [](const auto& str, size_t* pos, int base) {
            return std::stoul(str, pos, base);
        });

        return val != std::nullopt;
    }

    bool sscanner::hasNextLongLong(int base) {
        if (!hasNext()) {
            return false;
        }

        std::optional<long long> val = parseToken<long long>(next.token, base, [](const auto& str, size_t* pos, int base) {
            return std::stoll(str, pos, base);
        });

        return val != std::nullopt;
    }

    bool sscanner::hasPrevLongLong(int base) {
        if (!hasPrev()) {
            return false;
        }

        std::optional<long long> val = parseToken<long long>(prev.token, base, [](const auto& str, size_t* pos, int base) {
            return std::stoll(str, pos, base);
        });

        return val != std::nullopt;
    }

    bool sscanner::hasNextULongLong(int base) {
        if (!hasNext()) {
            return false;
        }

        if (next.token.starts_with('-')) {
            return false;
        }

        std::optional<unsigned long long> val = parseToken<unsigned long long>(next.token, base, [](const auto& str, size_t* pos, int base) {
            return std::stoull(str, pos, base);
        });

        return val != std::nullopt;
    }

    bool sscanner::hasPrevULongLong(int base) {
        if (!hasPrev()) {
            return false;
        }

        if (prev.token.starts_with('-')) {
            return false;
        }

        std::optional<unsigned long long> val = parseToken<unsigned long long>(prev.token, base, [](const auto& str, size_t* pos, int base) {
            return std::stoull(str, pos, base);
        });

        return val != std::nullopt;
    }

    bool sscanner::hasNextFloat() {
        if (!hasNext()) {
            return false;
        }

        std::optional<float> val = parseToken<float>(next.token, 0, [](const auto& str, size_t* pos, int base) {
            return std::stold(str, pos);
        });

        return val != std::nullopt;
    }

    bool sscanner::hasPrevFloat() {
        if (!hasPrev()) {
            return false;
        }

        std::optional<float> val = parseToken<float>(prev.token, 0, [](const auto& str, size_t* pos, int base) {
            return std::stold(str, pos);
        });

        return val != std::nullopt;
    }

    bool sscanner::hasNextDouble() {
        if (!hasNext()) {
            return false;
        }

        std::optional<double> val = parseToken<double>(next.token, 0, [](const auto& str, size_t* pos, int base) {
            return std::stod(str, pos);
        });

        return val != std::nullopt;
    }

    bool sscanner::hasPrevDouble() {
        if (!hasPrev()) {
            return false;
        }

        std::optional<double> val = parseToken<double>(prev.token, 0, [](const auto& str, size_t* pos, int base) {
            return std::stod(str, pos);
        });

        return val != std::nullopt;
    }

    bool sscanner::hasNextLongDouble() {
        if (!hasNext()) {
            return false;
        }

        std::optional<long double> val = parseToken<long double>(next.token, 0, [](const auto& str, size_t* pos, int base) {
            return std::stold(str, pos);
        });

        return val != std::nullopt;
    }

    bool sscanner::hasPrevLongDouble() {
        if (!hasPrev()) {
            return false;
        }

        std::optional<long double> val = parseToken<long double>(prev.token, 0, [](const auto& str, size_t* pos, int base) {
            return std::stold(str, pos);
        });

        return val != std::nullopt;
    }
}