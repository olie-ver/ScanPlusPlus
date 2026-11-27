#include "../../include/iscanner.hpp"
#include "../../include/internal/check_type.hpp"

#include <iostream>

namespace scanpp {
    std::optional<char> iscanner::getFirstChar() {
        if (hasFirstChar()) {
            next.clear();
            prev.clear();

            readForward = true;

            curPos = 0;
            tokenStart = 0;
            tokenEnd = 0;

            return buffer[0];
        }

        return std::nullopt;
    }

    std::optional<char> iscanner::getNextChar() {
        if (hasNextChar()) {
            next.clear();
            prev.clear();

            readForward = true;

            curPos++;
            tokenStart = curPos;
            tokenEnd = curPos;

            return buffer[curPos];
        }

        return std::nullopt;
    }

    std::optional<char> iscanner::getPrevChar() {
        if (hasPrevChar()) {
            curPos--;

            tokenStart = curPos;
            tokenEnd = curPos;
            readForward = false;

            next.clear();
            prev.clear();

            return buffer[curPos];
        }

        return std::nullopt;
    }

    std::optional<char> iscanner::getLastChar() {
        if (hasLastChar()) {
            curPos = buffer.size() - 2;
            tokenStart = curPos;
            tokenEnd = curPos;
            
            readForward = false;

            next.clear();
            prev.clear();
            return buffer[buffer.size() - 2];
        }

        return std::nullopt;
    }

    std::optional<unsigned char> iscanner::getFirstUChar() {
        if (hasFirstUChar()) {
            next.clear();
            prev.clear();

            readForward = true;

            curPos = 0;
            tokenStart = 0;
            tokenEnd = 0;

            return buffer[0];
        }

        return std::nullopt;
    }

    std::optional<unsigned char> iscanner::getNextUChar() {
        if (hasNextUChar()) {
            next.clear();
            prev.clear();

            readForward = true;

            curPos++;
            tokenStart = curPos;
            tokenEnd = curPos;

            return buffer[curPos];
        }

        return std::nullopt;
    }

    std::optional<unsigned char> iscanner::getPrevUChar() {
        if (hasPrevUChar()) {
            curPos--;
            tokenStart = curPos;
            tokenEnd = curPos;
            readForward = false;

            next.clear();
            prev.clear();
            return buffer[curPos];
        }

        return std::nullopt;
    }

    std::optional<unsigned char> iscanner::getLastUChar() {
        if (hasLastUChar()) {
            curPos = buffer.size() - 2;
            tokenStart = curPos;
            tokenEnd = curPos;
            readForward = false;

            next.clear();
            prev.clear();
            return buffer.back();
        }

        return std::nullopt;
    }

    // std::optional<bool> iscanner::getNextBool() {
    //     if (!hasNext()) {
    //         return std::nullopt;
    //     }

    //     if (next.empty()) {
    //         next = findNext(curPos);
    //     }

    //     curPos = next.tokenEnd;
    //     tokenEnd = next.tokenEnd;
    //     tokenStart = next.tokenStart;

    //     std::string token = next.token;

    //     std::pair<bool, bool> val = internal::isBool(token);

    //     next.clear();
    //     prev.clear();

    //     if (!val.first) {
    //         return std::nullopt;
    //     }

    //     return val.second;
    // }

    // std::optional<bool> iscanner::getPrevBool() {
    //     if (!hasPrev()) {
    //         return std::nullopt;
    //     }

    //     if (prev.empty()) {
    //         prev = findPrev(curPos);
    //     }

    //     curPos = prev.tokenEnd;
    //     tokenEnd = prev.tokenEnd;
    //     tokenStart = prev.tokenStart;

    //     std::string token = prev.token;

    //     std::pair<bool, bool> val = internal::isBool(token);

    //     next.clear();
    //     prev.clear();

    //     if (!val.first) {
    //         return std::nullopt;
    //     }

    //     return val.second;
    // }

    // std::optional<short> iscanner::getNextShort(int base) {
    //     if (!hasNext()) {
    //         return std::nullopt;
    //     } 

    //     if (next.empty()) {
    //         next = findNext(curPos);
    //     }

    //     curPos = next.tokenEnd;
    //     tokenEnd = next.tokenEnd;
    //     tokenStart = next.tokenStart;

    //     std::optional<long> val = internal::parseToken<long>(next.token, [base](const auto& str, size_t* pos) {
    //         return std::stol(str, pos, base);
    //     });

    //     next.clear();
    //     prev.clear();

    //     if (val == std::nullopt || *val > SHRT_MAX || *val < SHRT_MIN) {
    //         return std::nullopt;
    //     }

    //     std::optional<short> retVal;

    //     *retVal = static_cast<short>(*val);

    //     return retVal;
    // }

    // std::optional<short> iscanner::getPrevShort(int base) {
    //     if (!hasPrev()) {
    //         return std::nullopt;
    //     }

    //     if (prev.empty()) {
    //         prev = findPrev(curPos);
    //     }

    //     curPos = prev.tokenStart;
    //     tokenStart = prev.tokenStart;
    //     tokenEnd = prev.tokenEnd;

    //     std::optional<long> val = internal::parseToken<long>(prev.token, [base](const auto& str, size_t* pos) {
    //         return std::stol(str, pos, base);
    //     });

    //     next.clear();
    //     prev.clear();

    //     if (val == std::nullopt || *val > SHRT_MAX || *val < SHRT_MIN) {
    //         return std::nullopt;
    //     }

    //     std::optional<short> retVal;

    //     *retVal = static_cast<short>(*val);
    //     return retVal;
    // }

    // std::optional<unsigned short> iscanner::getNextUShort(int base) {
    //     if (!hasNext()) {
    //         return std::nullopt;
    //     } 

    //     if (next.empty()) {
    //         next = findNext(curPos);
    //     }

    //     curPos = next.tokenEnd;
    //     tokenEnd = next.tokenEnd;
    //     tokenStart = next.tokenStart;

    //     std::optional<unsigned long> val = internal::parseToken<unsigned long>(next.token, [base](const auto& str, size_t* pos) {
    //         return std::stoul(str, pos, base);
    //     });

    //     next.clear();
    //     prev.clear();

    //     if (val == std::nullopt || *val > USHRT_MAX) {
    //         return std::nullopt;
    //     }

    //     std::optional<unsigned short> retVal;

    //     *retVal = static_cast<unsigned short>(*val);

    //     return retVal;
    // }

    // std::optional<unsigned short> iscanner::getPrevUShort(int base) {
    //     if (!hasPrev()) {
    //         return std::nullopt;
    //     }

    //     if (prev.empty()) {
    //         prev = findPrev(curPos);
    //     }

    //     curPos = prev.tokenStart;
    //     tokenStart = prev.tokenStart;
    //     tokenEnd = prev.tokenEnd;

    //     std::optional<unsigned long> val = internal::parseToken<unsigned long>(prev.token, [base](const auto& str, size_t* pos) {
    //         return std::stoul(str, pos, base);
    //     });

    //     next.clear();
    //     prev.clear();

    //     if (val == std::nullopt || *val > USHRT_MAX) {
    //         return std::nullopt;
    //     }

    //     std::optional<unsigned short> retVal;

    //     *retVal = static_cast<unsigned short>(*val);
    //     return retVal;
    // }

    // std::optional<int> iscanner::getNextInt(int base) {
    //     if (!hasNext()) {
    //         return std::nullopt;
    //     } 

    //     if (next.empty()) {
    //         next = findNext(curPos);
    //     }

    //     curPos = next.tokenEnd;
    //     tokenEnd = next.tokenEnd;
    //     tokenStart = next.tokenStart;

    //     std::optional<int> val = internal::parseToken<int>(next.token, [base](const auto& str, size_t* pos) {
    //         return std::stoi(str, pos, base);
    //     });

    //     next.clear();
    //     prev.clear();

    //     return val;
    // }

    // std::optional<int> iscanner::getPrevInt(int base) {
    //     if (!hasPrev()) {
    //         return std::nullopt;
    //     }

    //     if (prev.empty()) {
    //         prev = findPrev(curPos);
    //     }

    //     curPos = prev.tokenStart;
    //     tokenStart = prev.tokenStart;
    //     tokenEnd = prev.tokenEnd;

    //     std::optional<int> val = internal::parseToken<int>(prev.token, [base](const auto& str, size_t* pos) {
    //         return std::stoi(str, pos, base);
    //     });

    //     next.clear();
    //     prev.clear();

    //     return val;
    // }

    // std::optional<unsigned int> iscanner::getNextUInt(int base) {
    //     if (!hasNext()) {
    //         return std::nullopt;
    //     } 

    //     if (next.empty()) {
    //         next = findNext(curPos);
    //     }

    //     curPos = next.tokenEnd;
    //     tokenEnd = next.tokenEnd;
    //     tokenStart = next.tokenStart;

    //     std::optional<unsigned long> val = internal::parseToken<unsigned long>(next.token, [base](const auto& str, size_t* pos) {
    //         return std::stoul(str, pos, base);
    //     });

    //     next.clear();
    //     prev.clear();

    //     if (val == std::nullopt || *val > UINT_MAX) {
    //         return std::nullopt;
    //     }

    //     std::optional<unsigned int> retVal;
    //     *retVal = static_cast<unsigned int>(*val);

    //     return retVal;
    // }

    // std::optional<unsigned int> iscanner::getPrevUInt(int base) {
    //     if (!hasPrev()) {
    //         return std::nullopt;
    //     }

    //     if (prev.empty()) {
    //         prev = findPrev(curPos);
    //     }

    //     curPos = prev.tokenStart;
    //     tokenStart = prev.tokenStart;
    //     tokenEnd = prev.tokenEnd;

    //     std::optional<unsigned long> val = internal::parseToken<unsigned long>(prev.token, [base](const auto& str, size_t* pos) {
    //         return std::stoul(str, pos, base);
    //     });

    //     next.clear();
    //     prev.clear();

    //     if (val == std::nullopt || *val > UINT_MAX) {
    //         return std::nullopt;
    //     }

    //     std::optional<unsigned int> retVal;
    //     *retVal = static_cast<unsigned int>(*val);

    //     return retVal;
    // }
}