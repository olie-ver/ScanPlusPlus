#include "../../include/sscanner.hpp"
#include "../../include/internal/check_type.hpp"

#include <limits.h>

namespace scanpp {
    bool sscanner::hasFirstChar() {
        return _size > 0;
    }

    bool sscanner::hasNextChar() {
        return curPos + 1 < _size;
    }

    bool sscanner::hasPrevChar() {
        return curPos - 1 >= 0;
    }

    bool sscanner::hasLastChar() {
        return _size > 0;
    }

    bool sscanner::hasFirstUChar() {
        return _size > 0;
    }

    bool sscanner::hasNextUChar() {
        return curPos + 1 < _size;
    }

    bool sscanner::hasPrevUChar() {
        return curPos - 1 >= 0;
    }

    bool sscanner::hasLastUChar() {
        return _size > 0;
    }

    bool sscanner::hasNextBool() {
        if (!hasNext()) {
            return false;
        }

        std::string token = next.token;
        return internal::isBool(token).first;
    }

    bool sscanner::hasPrevBool() {
        if (!hasPrev()) {
            return false;
        }

        std::string token = prev.token;

        return internal::isBool(token).first;
    }

    bool sscanner::hasNextShort(int base) {
        if (!hasNext()) {
            return false;
        }

        std::optional<long> val = internal::parseToken<long>(next.token, [base](const auto& str, size_t* pos) {
            return std::stol(str, pos, base);
        });

        return val != std::nullopt && *val <= SHRT_MAX && *val >= SHRT_MIN;
    }

    bool sscanner::hasPrevShort(int base) {
        if (!hasPrev()) {
            return false;
        }

        std::optional<long> val = internal::parseToken<long>(prev.token, [base](const auto& str, size_t* pos) {
            return std::stol(str, pos, base);
        });

        return val != std::nullopt && *val <= SHRT_MAX && *val >= SHRT_MIN;
    }

    bool sscanner::hasNextUShort(int base) {
        if (!hasNext()) {
            return false;
        }

        std::optional<unsigned long> val = internal::parseToken<unsigned long>(next.token, [base](const auto& str, size_t* pos) {
            return std::stoul(str, pos, base);
        });

        return val != std::nullopt && *val <= USHRT_MAX;
    }

    bool sscanner::hasPrevUShort(int base) {
        if (!hasPrev()) {
            return false;
        }

        std::optional<unsigned long> val = internal::parseToken<unsigned long>(prev.token, [base](const auto& str, size_t* pos) {
            return std::stoul(str, pos, base);
        });

        return val != std::nullopt && *val <= USHRT_MAX;
    }

    bool sscanner::hasNextInt(int base) {
        if (!hasNext()) {
            return false;
        }

        std::optional<int> val = internal::parseToken<int>(next.token, [base](const auto& str, size_t* pos) {
            return std::stoi(str, pos, base);
        });

        return val != std::nullopt;
    }

    bool sscanner::hasPrevInt(int base) {
        if (!hasPrev()) {
            return false;
        }

        std::optional<int> val = internal::parseToken<int>(prev.token, [base](const auto& str, size_t* pos) {
            return std::stoi(str, pos, base);
        });

        return val != std::nullopt;
    }

    bool sscanner::hasNextUInt(int base) {
        if (!hasNext()) {
            return false;
        }

        std::optional<unsigned long> val = internal::parseToken<unsigned long>(next.token, [base](const auto& str, size_t* pos) {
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

        std::optional<unsigned long> val = internal::parseToken<unsigned long>(prev.token, [base](const auto& str, size_t* pos) {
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

        std::optional<long> val = internal::parseToken<long>(next.token, [base](const auto& str, size_t* pos) {
            return std::stol(str, pos, base);
        });

        return val != std::nullopt;
    }

    bool sscanner::hasPrevLong(int base) {
        if (!hasPrev()) {
            return false;
        }

        std::optional<long> val = internal::parseToken<long>(prev.token, [base](const auto& str, size_t* pos) {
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

        std::optional<unsigned long> val = internal::parseToken<unsigned long>(next.token, [base](const auto& str, size_t* pos) {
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

        std::optional<unsigned long> val = internal::parseToken<unsigned long>(prev.token, [base](const auto& str, size_t* pos) {
            return std::stoul(str, pos, base);
        });

        return val != std::nullopt;
    }

    bool sscanner::hasNextLongLong(int base) {
        if (!hasNext()) {
            return false;
        }

        std::optional<long long> val = internal::parseToken<long long>(next.token, [base](const auto& str, size_t* pos) {
            return std::stoll(str, pos, base);
        });

        return val != std::nullopt;
    }

    bool sscanner::hasPrevLongLong(int base) {
        if (!hasPrev()) {
            return false;
        }

        std::optional<long long> val = internal::parseToken<long long>(prev.token, [base](const auto& str, size_t* pos) {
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

        std::optional<unsigned long long> val = internal::parseToken<unsigned long long>(next.token, [base](const auto& str, size_t* pos) {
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

        std::optional<unsigned long long> val = internal::parseToken<unsigned long long>(prev.token, [base](const auto& str, size_t* pos) {
            return std::stoull(str, pos, base);
        });

        return val != std::nullopt;
    }

    bool sscanner::hasNextFloat() {
        if (!hasNext()) {
            return false;
        }

        std::optional<float> val = internal::parseToken<float>(next.token, [](const auto& str, size_t* pos) {
            return std::stof(str, pos);
        });

        return val != std::nullopt;
    }

    bool sscanner::hasPrevFloat() {
        if (!hasPrev()) {
            return false;
        }

        std::optional<float> val = internal::parseToken<float>(prev.token, [](const auto& str, size_t* pos) {
            return std::stof(str, pos);
        });

        return val != std::nullopt;
    }

    bool sscanner::hasNextDouble() {
        if (!hasNext()) {
            return false;
        }

        std::optional<double> val = internal::parseToken<double>(next.token, [](const auto& str, size_t* pos) {
            return std::stod(str, pos);
        });

        return val != std::nullopt;
    }

    bool sscanner::hasPrevDouble() {
        if (!hasPrev()) {
            return false;
        }

        std::optional<double> val = internal::parseToken<double>(prev.token, [](const auto& str, size_t* pos) {
            return std::stod(str, pos);
        });

        return val != std::nullopt;
    }

    bool sscanner::hasNextLongDouble() {
        if (!hasNext()) {
            return false;
        }

        std::optional<long double> val = internal::parseToken<long double>(next.token, [](const auto& str, size_t* pos) {
            return std::stold(str, pos);
        });

        return val != std::nullopt;
    }

    bool sscanner::hasPrevLongDouble() {
        if (!hasPrev()) {
            return false;
        }

        std::optional<long double> val = internal::parseToken<long double>(prev.token, [](const auto& str, size_t* pos) {
            return std::stold(str, pos);
        });

        return val != std::nullopt;
    }
}