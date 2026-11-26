#include "../../include/iscanner.hpp"
#include "../../include/internal/check_type.hpp"

#include <iostream>

namespace scanpp {
    bool iscanner::hasFirstChar() {
        return buffer.size() > 0;
    }

    bool iscanner::hasNextChar() {
        return curPos + 1 < buffer.size();
    }

    bool iscanner::hasLastChar() {
        return buffer.size() > 0;
    }

    bool iscanner::hasPrevChar() {
        std::cout << "CURPOS: " << curPos << std::endl;
        return curPos > 1;
    }

    bool iscanner::hasFirstUChar() {
        return buffer.size() > 0;
    }

    bool iscanner::hasNextUChar() {
        return curPos + 1 < buffer.size();
    }

    bool iscanner::hasLastUChar() {
        return buffer.size() > 0;
    }

    bool iscanner::hasPrevUChar() {
        return curPos - 1 > 0;
    }
    
    // bool iscanner::hasNextBool() {
    //     if (!hasNext()) {
    //         return false;
    //     }

    //     if (next.empty()) {
    //         next = findNext(curPos);
    //     }

    //     std::string token = next.token;
    //     return internal::isBool(token).first;
    // }

    // bool iscanner::hasPrevBool() {
    //     if (!hasPrev()) {
    //         return false;
    //     }

    //     if (prev.empty()) {
    //         prev = findPrev(curPos);
    //     }

    //     std::string token = prev.token;

    //     return internal::isBool(token).first;
    // }

    // bool iscanner::hasNextShort(int base) {
    //     if (!hasNext()) {
    //         return false;
    //     }

    //     if (next.empty()) {
    //         next = findNext(curPos);
    //     }

    //     std::optional<long> val = internal::parseToken<long>(next.token, [base](const auto& str, size_t* pos) {
    //         return std::stol(str, pos, base);
    //     });

    //     return val != std::nullopt && *val <= SHRT_MAX && *val >= SHRT_MIN;
    // }

    // bool iscanner::hasPrevShort(int base) {
    //     if (!hasPrev()) {
    //         return false;
    //     }

    //     if (prev.empty()) {
    //         prev = findNext(curPos);
    //     }

    //     std::optional<long> val = internal::parseToken<long>(prev.token, [base](const auto& str, size_t* pos) {
    //         return std::stol(str, pos, base);
    //     });

    //     return val != std::nullopt && *val <= SHRT_MAX && *val >= SHRT_MIN;
    // }

    // bool iscanner::hasNextUShort(int base) {
    //     if (!hasNext()) {
    //         return false;
    //     }

    //     if (next.empty()) {
    //         next = findNext(curPos);
    //     }

    //     std::optional<unsigned long> val = internal::parseToken<unsigned long>(next.token, [base](const auto& str, size_t* pos) {
    //         return std::stoul(str, pos, base);
    //     });

    //     return val != std::nullopt && *val <= USHRT_MAX;
    // }

    // bool iscanner::hasPrevUShort(int base) {
    //     if (!hasPrev()) {
    //         return false;
    //     }

    //     if (prev.empty()) {
    //         prev = findPrev(curPos);
    //     }

    //     std::optional<unsigned long> val = internal::parseToken<unsigned long>(prev.token, [base](const auto& str, size_t* pos) {
    //         return std::stoul(str, pos, base);
    //     });

    //     return val != std::nullopt && *val <= USHRT_MAX;
    // }

    // bool iscanner::hasNextInt(int base) {
    //     if (!hasNext()) {
    //         return false;
    //     }

    //     if (next.empty()) {
    //         next = findNext(curPos);
    //     }

    //     std::optional<int> val = internal::parseToken<int>(next.token, [base](const auto& str, size_t* pos) {
    //         return std::stoi(str, pos, base);
    //     });

    //     return val != std::nullopt;
    // }

    // bool iscanner::hasPrevInt(int base) {
    //     if (!hasPrev()) {
    //         return false;
    //     }

    //     if (prev.empty()) {
    //         prev = findPrev(curPos);
    //     }

    //     std::optional<int> val = internal::parseToken<int>(prev.token, [base](const auto& str, size_t* pos) {
    //         return std::stoi(str, pos, base);
    //     });

    //     return val != std::nullopt;
    // }

    // bool iscanner::hasNextUInt(int base) {
    //     if (!hasNext()) {
    //         return false;
    //     }

    //     if (next.empty()) {
    //         next = findNext(curPos);
    //     }

    //     std::optional<unsigned long> val = internal::parseToken<unsigned long>(next.token, [base](const auto& str, size_t* pos) {
    //         return std::stoul(str, pos, base);
    //     });

    //     if (val == std::nullopt) {
    //         return false;
    //     }

    //     return *val <= UINT_MAX;
    // }

    // bool iscanner::hasPrevUInt(int base) {
    //     if (!hasPrev()) {
    //         return false;
    //     }

    //     if (prev.empty()) {
    //         prev = findPrev(curPos);
    //     }

    //     std::optional<unsigned long> val = internal::parseToken<unsigned long>(prev.token, [base](const auto& str, size_t* pos) {
    //         return std::stoul(str, pos, base);
    //     });

    //     if (val == std::nullopt) {
    //         return false;
    //     }

    //     return *val <= UINT_MAX;
    // }

    // bool iscanner::hasNextLong(int base) {
    //     if (!hasNext()) {
    //         return false;
    //     }

    //     if (next.empty()) {
    //         next = findNext(curPos);
    //     }

    //     std::optional<long> val = internal::parseToken<long>(next.token, [base](const auto& str, size_t* pos) {
    //         return std::stol(str, pos, base);
    //     });

    //     return val != std::nullopt;
    // }

    // bool iscanner::hasPrevLong(int base) {
    //     if (!hasPrev()) {
    //         return false;
    //     }

    //     if (prev.empty()) {
    //         prev = findPrev(curPos);
    //     }

    //     std::optional<long> val = internal::parseToken<long>(prev.token, [base](const auto& str, size_t* pos) {
    //         return std::stol(str, pos, base);
    //     });

    //     return val != std::nullopt;
    // }

    // bool iscanner::hasNextULong(int base) {
    //     if (!hasNext()) {
    //         return false;
    //     }

    //     if (next.empty()) {
    //         next = findNext(curPos);
    //     }

    //     if (next.token.starts_with('-')) {
    //         return false;
    //     }

    //     std::optional<unsigned long> val = internal::parseToken<unsigned long>(next.token, [base](const auto& str, size_t* pos) {
    //         return std::stoul(str, pos, base);
    //     });

    //     return val != std::nullopt;
    // }

    // bool iscanner::hasPrevULong(int base) {
    //     if (!hasPrev()) {
    //         return false;
    //     }

    //     if (prev.empty()) {
    //         prev = findPrev(curPos);
    //     }

    //     if (prev.token.starts_with('-')) {
    //         return false;
    //     }

    //     std::optional<unsigned long> val = internal::parseToken<unsigned long>(prev.token, [base](const auto& str, size_t* pos) {
    //         return std::stoul(str, pos, base);
    //     });

    //     return val != std::nullopt;
    // }

    // bool iscanner::hasNextLongLong(int base) {
    //     if (!hasNext()) {
    //         return false;
    //     }

    //     if (next.empty()) {
    //         next = findNext(curPos);
    //     }

    //     std::optional<long long> val = internal::parseToken<long long>(next.token, [base](const auto& str, size_t* pos) {
    //         return std::stoll(str, pos, base);
    //     });

    //     return val != std::nullopt;
    // }

    // bool iscanner::hasPrevLongLong(int base) {
    //     if (!hasPrev()) {
    //         return false;
    //     }

    //     if (prev.empty()) {
    //         prev = findPrev(curPos);
    //     }

    //     std::optional<long long> val = internal::parseToken<long long>(prev.token, [base](const auto& str, size_t* pos) {
    //         return std::stoll(str, pos, base);
    //     });

    //     return val != std::nullopt;
    // }

    // bool iscanner::hasNextULongLong(int base) {
    //     if (!hasNext()) {
    //         return false;
    //     }

    //     if (next.empty()) {
    //         next = findNext(curPos);
    //     }

    //     if (next.token.starts_with('-')) {
    //         return false;
    //     }

    //     std::optional<unsigned long long> val = internal::parseToken<unsigned long long>(next.token, [base](const auto& str, size_t* pos) {
    //         return std::stoull(str, pos, base);
    //     });

    //     return val != std::nullopt;
    // }

    // bool iscanner::hasPrevULongLong(int base) {
    //     if (!hasPrev()) {
    //         return false;
    //     }

    //     if (prev.empty()) {
    //         prev = findPrev(curPos);
    //     }

    //     if (prev.token.starts_with('-')) {
    //         return false;
    //     }

    //     std::optional<unsigned long long> val = internal::parseToken<unsigned long long>(prev.token, [base](const auto& str, size_t* pos) {
    //         return std::stoull(str, pos, base);
    //     });

    //     return val != std::nullopt;
    // }

    // bool iscanner::hasNextFloat() {
    //     if (!hasNext()) {
    //         return false;
    //     }

    //     if (next.empty()) {
    //         next = findNext(curPos);
    //     }

    //     std::optional<float> val = internal::parseToken<float>(next.token, [](const auto& str, size_t* pos) {
    //         return std::stof(str, pos);
    //     });

    //     return val != std::nullopt;
    // }

    // bool iscanner::hasPrevFloat() {
    //     if (!hasPrev()) {
    //         return false;
    //     }

    //     if (prev.empty()) {
    //         prev = findPrev(curPos);
    //     }

    //     std::optional<float> val = internal::parseToken<float>(prev.token, [](const auto& str, size_t* pos) {
    //         return std::stof(str, pos);
    //     });

    //     return val != std::nullopt;
    // }

    // bool iscanner::hasNextDouble() {
    //     if (!hasNext()) {
    //         return false;
    //     }

    //     if (next.empty()) {
    //         next = findNext(curPos);
    //     }

    //     std::optional<double> val = internal::parseToken<double>(next.token, [](const auto& str, size_t* pos) {
    //         return std::stod(str, pos);
    //     });

    //     return val != std::nullopt;
    // }

    // bool iscanner::hasPrevDouble() {
    //     if (!hasPrev()) {
    //         return false;
    //     }

    //     if (prev.empty()) {
    //         prev = findPrev(curPos);
    //     }

    //     std::optional<double> val = internal::parseToken<double>(prev.token, [](const auto& str, size_t* pos) {
    //         return std::stod(str, pos);
    //     });

    //     return val != std::nullopt;
    // }

    // bool iscanner::hasNextLongDouble() {
    //     if (!hasNext()) {
    //         return false;
    //     }

    //     if (next.empty()) {
    //         next = findNext(curPos);
    //     }

    //     std::optional<long double> val = internal::parseToken<long double>(next.token, [](const auto& str, size_t* pos) {
    //         return std::stold(str, pos);
    //     });

    //     return val != std::nullopt;
    // }

    // bool iscanner::hasPrevLongDouble() {
    //     if (!hasPrev()) {
    //         return false;
    //     }

    //     if (prev.empty()) {
    //         prev = findPrev(curPos);
    //     }

    //     std::optional<long double> val = internal::parseToken<long double>(prev.token, [](const auto& str, size_t* pos) {
    //         return std::stold(str, pos);
    //     });

    //     return val != std::nullopt;
    // }
}