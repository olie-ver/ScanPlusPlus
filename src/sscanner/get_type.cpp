#include "../../include/sscanner.hpp"
#include "../../include/internal/check_type.hpp"

namespace scanpp {
    std::optional<bool> sscanner::getNextBool() {
        if (!hasNext()) {
            return std::nullopt;
        }

        curPos = next.tokenEnd;
        tokenEnd = next.tokenEnd;
        tokenStart = next.tokenStart;

        std::string token = next.token;
        std::pair<bool, bool> val = internal::isBool(token);

        next.clear();
        prev.clear();

        if (!val.first) {
            return std::nullopt;
        }

        return val.second;
    }

    std::optional<bool> sscanner::getPrevBool() {
        if (!hasPrev()) {
            return std::nullopt;
        }

        curPos = prev.tokenStart;
        tokenStart = prev.tokenStart;
        tokenEnd = prev.tokenEnd;

        std::string token = prev.token;
        std::pair<bool, bool> val = internal::isBool(token);

        next.clear();
        prev.clear();

        if (!val.first) {
            return std::nullopt;
        }

        return val.second;
    }

    std::optional<char> sscanner::getFirstChar() {
        if (_size > 0) {
            curPos = 0;
            tokenStart = 0;
            tokenEnd = 0;
            readForward = true;
            
            next.clear();
            prev.clear();

            return buffer[0];
        }

        return std::nullopt;
    }

    std::optional<char> sscanner::getNextChar() {
        if (hasNextChar()) {
            curPos++;
            tokenStart = curPos;
            tokenEnd = curPos;
            readForward = true;

            next.clear();
            prev.clear();
            return buffer[curPos];
        }

        return std::nullopt;
    }

    std::optional<char> sscanner::getPrevChar() {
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
    
    std::optional<char> sscanner::getLastChar() {
        if (_size > 0) {
            curPos = _size - 1;
            tokenStart = _size;
            tokenEnd = _size;
            readForward = false;

            next.clear();
            prev.clear();
            return buffer[_size - 1];
        }
        return std::nullopt;
    }

    std::optional<unsigned char> sscanner::getFirstUChar() {
        if (_size > 0) {
            curPos = 0;
            tokenStart = 0;
            tokenEnd = 0;
            readForward = true;
            
            next.clear();
            prev.clear();

            return std::bit_cast<unsigned char>(buffer[0]);
        }

        return std::nullopt;
    }

    std::optional<unsigned char> sscanner::getNextUChar() {
        if (hasNextChar()) {
            curPos++;
            tokenStart = curPos;
            tokenEnd = curPos;
            readForward = true;

            next.clear();
            prev.clear();
            return std::bit_cast<unsigned char>(buffer[curPos]);
        }

        return std::nullopt;
    }

    std::optional<unsigned char> sscanner::getPrevUChar() {
        if (hasPrevChar()) {
            curPos--;
            tokenStart = curPos;
            tokenEnd = curPos;
            readForward = false;

            next.clear();
            prev.clear();
            return std::bit_cast<unsigned char>(buffer[curPos]);
        }

        return std::nullopt;
    }
    
    std::optional<unsigned char> sscanner::getLastUChar() {
        if (_size > 0) {
            curPos = _size - 1;
            tokenStart = _size;
            tokenEnd = _size;
            readForward = false;

            next.clear();
            prev.clear();
            return std::bit_cast<unsigned char>(buffer[_size - 1]);
        }
        return std::nullopt;
    }

    std::optional<short> sscanner::getNextShort(int base) {
        if (!hasNext()) {
            return std::nullopt;
        } 

        curPos = next.tokenEnd;
        tokenEnd = next.tokenEnd;
        tokenStart = next.tokenStart;

        std::optional<long> val = internal::parseToken<long>(next.token, [base](const auto& str, size_t* pos) {
            return std::stol(str, pos, base);
        });

        next.clear();
        prev.clear();

        if (val == std::nullopt || *val > SHRT_MAX || *val < SHRT_MIN) {
            return std::nullopt;
        }

        std::optional<short> retVal;

        *retVal = static_cast<short>(*val);

        return retVal;
    }

    std::optional<short> sscanner::getPrevShort(int base) {
        if (!hasPrev()) {
            return std::nullopt;
        }

        curPos = prev.tokenStart;
        tokenStart = prev.tokenStart;
        tokenEnd = prev.tokenEnd;

        std::optional<long> val = internal::parseToken<long>(prev.token, [base](const auto& str, size_t* pos) {
            return std::stol(str, pos, base);
        });

        next.clear();
        prev.clear();

        if (val == std::nullopt || *val > SHRT_MAX || *val < SHRT_MIN) {
            return std::nullopt;
        }

        std::optional<short> retVal;

        *retVal = static_cast<short>(*val);
        return retVal;
    }

    std::optional<unsigned short> sscanner::getNextUShort(int base) {
        if (!hasNext()) {
            return std::nullopt;
        } 

        curPos = next.tokenEnd;
        tokenEnd = next.tokenEnd;
        tokenStart = next.tokenStart;

        std::optional<unsigned long> val = internal::parseToken<unsigned long>(next.token, [base](const auto& str, size_t* pos) {
            return std::stoul(str, pos, base);
        });

        next.clear();
        prev.clear();

        if (val == std::nullopt || *val > USHRT_MAX) {
            return std::nullopt;
        }

        std::optional<unsigned short> retVal;

        *retVal = static_cast<unsigned short>(*val);

        return retVal;
    }

    std::optional<unsigned short> sscanner::getPrevUShort(int base) {
        if (!hasPrev()) {
            return std::nullopt;
        }

        curPos = prev.tokenStart;
        tokenStart = prev.tokenStart;
        tokenEnd = prev.tokenEnd;

        std::optional<unsigned long> val = internal::parseToken<unsigned long>(prev.token, [base](const auto& str, size_t* pos) {
            return std::stoul(str, pos, base);
        });

        next.clear();
        prev.clear();

        if (val == std::nullopt || *val > USHRT_MAX) {
            return std::nullopt;
        }

        std::optional<unsigned short> retVal;

        *retVal = static_cast<unsigned short>(*val);
        return retVal;
    }

    std::optional<int> sscanner::getNextInt(int base) {
        if (!hasNext()) {
            return std::nullopt;
        } 

        curPos = next.tokenEnd;
        tokenEnd = next.tokenEnd;
        tokenStart = next.tokenStart;

        std::optional<int> val = internal::parseToken<int>(next.token, [base](const auto& str, size_t* pos) {
            return std::stoi(str, pos, base);
        });

        next.clear();
        prev.clear();

        return val;
    }

    std::optional<int> sscanner::getPrevInt(int base) {
        if (!hasPrev()) {
            return std::nullopt;
        }

        curPos = prev.tokenStart;
        tokenStart = prev.tokenStart;
        tokenEnd = prev.tokenEnd;

        std::optional<int> val = internal::parseToken<int>(prev.token, [base](const auto& str, size_t* pos) {
            return std::stoi(str, pos, base);
        });

        next.clear();
        prev.clear();

        return val;
    }

    std::optional<unsigned int> sscanner::getNextUInt(int base) {
        if (!hasNext()) {
            return std::nullopt;
        } 

        curPos = next.tokenEnd;
        tokenEnd = next.tokenEnd;
        tokenStart = next.tokenStart;

        std::optional<unsigned long> val = internal::parseToken<unsigned long>(next.token, [base](const auto& str, size_t* pos) {
            return std::stoul(str, pos, base);
        });

        next.clear();
        prev.clear();

        if (val == std::nullopt || *val > UINT_MAX) {
            return std::nullopt;
        }

        std::optional<unsigned int> retVal;
        *retVal = static_cast<unsigned int>(*val);

        return retVal;
    }

    std::optional<unsigned int> sscanner::getPrevUInt(int base) {
        if (!hasPrev()) {
            return std::nullopt;
        }

        curPos = prev.tokenStart;
        tokenStart = prev.tokenStart;
        tokenEnd = prev.tokenEnd;

        std::optional<unsigned long> val = internal::parseToken<unsigned long>(prev.token, [base](const auto& str, size_t* pos) {
            return std::stoul(str, pos, base);
        });

        next.clear();
        prev.clear();

        if (val == std::nullopt || *val > UINT_MAX) {
            return std::nullopt;
        }

        std::optional<unsigned int> retVal;
        *retVal = static_cast<unsigned int>(*val);

        return retVal;
    }

    std::optional<long> sscanner::getNextLong(int base) {
        if (!hasNext()) {
            return std::nullopt;
        } 

        curPos = next.tokenEnd;
        tokenEnd = next.tokenEnd;
        tokenStart = next.tokenStart;

        std::optional<long> val = internal::parseToken<long>(next.token, [base](const auto& str, size_t* pos) {
            return std::stol(str, pos, base);
        });

        next.clear();
        prev.clear();

        return val;
    }

    std::optional<long> sscanner::getPrevLong(int base) {
        if (!hasPrev()) {
            return std::nullopt;
        }

        curPos = prev.tokenStart;
        tokenStart = prev.tokenStart;
        tokenEnd = prev.tokenEnd;

        std::optional<long> val = internal::parseToken<long>(prev.token, [base](const auto& str, size_t* pos) {
            return std::stol(str, pos, base);
        });

        next.clear();
        prev.clear();

        return val;
    }

    std::optional<unsigned long> sscanner::getNextULong(int base) {
        if (!hasNext()) {
            return std::nullopt;
        } 

        curPos = next.tokenEnd;
        tokenEnd = next.tokenEnd;
        tokenStart = next.tokenStart;

        if (next.token.starts_with('-')) {
            next.clear();
            prev.clear();
            return std::nullopt;
        }

        std::optional<unsigned long> val = internal::parseToken<unsigned long>(next.token, [base](const auto& str, size_t* pos) {
            return std::stoul(str, pos, base);
        });

        next.clear();
        prev.clear();

        return val;
    }

    std::optional<unsigned long> sscanner::getPrevULong(int base) {
        if (!hasPrev()) {
            return std::nullopt;
        }

        curPos = prev.tokenStart;
        tokenStart = prev.tokenStart;
        tokenEnd = prev.tokenEnd;

        if (prev.token.starts_with('-')) {
            next.clear();
            prev.clear();
            return std::nullopt;
        }

        std::optional<unsigned long> val = internal::parseToken<unsigned long>(prev.token, [base](const auto& str, size_t* pos) {
            return std::stoul(str, pos, base);
        });

        next.clear();
        prev.clear();

        return val;
    }

    std::optional<long long> sscanner::getNextLongLong(int base) {
        if (!hasNext()) {
            return std::nullopt;
        } 

        curPos = next.tokenEnd;
        tokenEnd = next.tokenEnd;
        tokenStart = next.tokenStart;

        std::optional<long long> val = internal::parseToken<long long>(next.token, [base](const auto& str, size_t* pos) {
            return std::stoll(str, pos, base);
        });

        next.clear();
        prev.clear();

        return val;
    }

    std::optional<long long> sscanner::getPrevLongLong(int base) {
        if (!hasPrev()) {
            return std::nullopt;
        }

        curPos = prev.tokenStart;
        tokenStart = prev.tokenStart;
        tokenEnd = prev.tokenEnd;

        std::optional<long long> val = internal::parseToken<long long>(prev.token, [base](const auto& str, size_t* pos) {
            return std::stoll(str, pos, base);
        });

        next.clear();
        prev.clear();

        return val;
    }

    std::optional<unsigned long long> sscanner::getNextULongLong(int base) {
        if (!hasNext()) {
            return std::nullopt;
        } 

        curPos = next.tokenEnd;
        tokenEnd = next.tokenEnd;
        tokenStart = next.tokenStart;

        if (next.token.starts_with('-')) {
            next.clear();
            prev.clear();
            return std::nullopt;
        }

        std::optional<unsigned long long> val = internal::parseToken<unsigned long long>(next.token, [base](const auto& str, size_t* pos) {
            return std::stoull(str, pos, base);
        });

        next.clear();
        prev.clear();

        return val;
    }

    std::optional<unsigned long long> sscanner::getPrevULongLong(int base) {
        if (!hasPrev()) {
            return std::nullopt;
        }

        curPos = prev.tokenStart;
        tokenStart = prev.tokenStart;
        tokenEnd = prev.tokenEnd;

        if (prev.token.starts_with('-')) {
            next.clear();
            prev.clear();
            return std::nullopt;
        }

        std::optional<unsigned long long> val = internal::parseToken<unsigned long long>(prev.token, [base](const auto& str, size_t* pos) {
            return std::stoull(str, pos, base);
        });

        next.clear();
        prev.clear();

        return val;
    }

    std::optional<float> sscanner::getNextFloat() {
        if (!hasNext()) {
            return std::nullopt;
        }

        curPos = next.tokenEnd;
        tokenEnd = next.tokenEnd;
        tokenStart = next.tokenStart;

        std::optional<float> val = internal::parseToken<float>(next.token, [](const auto& str, size_t* pos) {
            return std::stof(str, pos);
        });

        next.clear();
        prev.clear();

        return val;
    }

    std::optional<float> sscanner::getPrevFloat() {
        if (!hasPrev()) {
            return std::nullopt;
        }

        curPos = prev.tokenStart;
        tokenStart = prev.tokenStart;
        tokenEnd = prev.tokenEnd;

        std::optional<float> val = internal::parseToken<float>(prev.token, [](const auto& str, size_t* pos) {
            return std::stof(str, pos);
        });

        next.clear();
        prev.clear();

        return val;
    }

    std::optional<double> sscanner::getNextDouble() {
        if (!hasNext()) {
            return std::nullopt;
        }

        curPos = next.tokenEnd;
        tokenEnd = next.tokenEnd;
        tokenStart = next.tokenStart;

        std::optional<double> val = internal::parseToken<double>(next.token, [](const auto& str, size_t* pos) {
            return std::stod(str, pos);
        });

        next.clear();
        prev.clear();

        return val;
    }

    std::optional<double> sscanner::getPrevDouble() {
        if (!hasPrev()) {
            return std::nullopt;
        }

        curPos = prev.tokenStart;
        tokenStart = prev.tokenStart;
        tokenEnd = prev.tokenEnd;

        std::optional<double> val = internal::parseToken<double>(prev.token, [](const auto& str, size_t* pos) {
            return std::stod(str, pos);
        });

        next.clear();
        prev.clear();

        return val;
    }

    std::optional<long double> sscanner::getNextLongDouble() {
        if (!hasNext()) {
            return std::nullopt;
        }

        curPos = next.tokenEnd;
        tokenEnd = next.tokenEnd;
        tokenStart = next.tokenStart;

        std::optional<long double> val = internal::parseToken<long double>(next.token, [](const auto& str, size_t* pos) {
            return std::stold(str, pos);
        });

        next.clear();
        prev.clear();

        return val;
    }

    std::optional<long double> sscanner::getPrevLongDouble() {
        if (!hasPrev()) {
            return std::nullopt;
        }

        curPos = prev.tokenStart;
        tokenStart = prev.tokenStart;
        tokenEnd = prev.tokenEnd;

        std::optional<long double> val = internal::parseToken<long double>(prev.token, [](const auto& str, size_t* pos) {
            return std::stod(str, pos);
        });

        next.clear();
        prev.clear();

        return val;
    }
}