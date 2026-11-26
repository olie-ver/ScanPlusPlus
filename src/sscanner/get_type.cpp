#include "../../include/sscanner.hpp"
#include "../../include/internal/check_type.hpp"

#include <iostream>

namespace scanpp {
    std::optional<bool> sscanner::getNextBool() {
        if (!hasNext()) {
            return std::nullopt;
        }

        curPos = next.tokenEnd;
        tokenEnd = next.tokenEnd;
        tokenStart = next.tokenStart;

        std::optional<bool> val = internal::getAs<bool>(next.token);

        next.clear();
        prev.clear();

        return val;
    }

    std::optional<bool> sscanner::getPrevBool() {
        if (!hasPrev()) {
            return std::nullopt;
        }

        curPos = prev.tokenStart;
        tokenStart = prev.tokenStart;
        tokenEnd = prev.tokenEnd;

        std::optional<bool> val = internal::getAs<bool>(prev.token);

        next.clear();
        prev.clear();

        return val;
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

        std::optional<short> val = internal::getAs<short>(next.token, base);

        next.clear();
        prev.clear();

        return val;
    }

    std::optional<short> sscanner::getPrevShort(int base) {
        if (!hasPrev()) {
            return std::nullopt;
        }

        curPos = prev.tokenStart;
        tokenStart = prev.tokenStart;
        tokenEnd = prev.tokenEnd;

        std::optional<short> val = internal::getAs<short>(prev.token, base);

        next.clear();
        prev.clear();

        return val;
    }

    std::optional<unsigned short> sscanner::getNextUShort(int base) {
        if (!hasNext()) {
            return std::nullopt;
        } 

        curPos = next.tokenEnd;
        tokenEnd = next.tokenEnd;
        tokenStart = next.tokenStart;

        std::optional<unsigned short> val = internal::getAs<unsigned short>(next.token, base);

        next.clear();
        prev.clear();

        return val;
    }

    std::optional<unsigned short> sscanner::getPrevUShort(int base) {
        if (!hasPrev()) {
            return std::nullopt;
        }

        curPos = prev.tokenStart;
        tokenStart = prev.tokenStart;
        tokenEnd = prev.tokenEnd;

        std::optional<unsigned short> val = internal::getAs<unsigned short>(prev.token, base);

        next.clear();
        prev.clear();

        return val;
    }

    std::optional<int> sscanner::getNextInt(int base) {
        if (!hasNext()) {
            return std::nullopt;
        } 

        curPos = next.tokenEnd;
        tokenEnd = next.tokenEnd;
        tokenStart = next.tokenStart;

        std::optional<int> val = internal::getAs<int>(next.token, base);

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

        std::optional<int> val = internal::getAs<int>(prev.token, base);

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

        std::optional<unsigned int> val = internal::getAs<unsigned int>(next.token, base);

        next.clear();
        prev.clear();

        return val;
    }

    std::optional<unsigned int> sscanner::getPrevUInt(int base) {
        if (!hasPrev()) {
            return std::nullopt;
        }

        curPos = prev.tokenStart;
        tokenStart = prev.tokenStart;
        tokenEnd = prev.tokenEnd;

        std::optional<unsigned int> val = internal::getAs<unsigned int>(prev.token, base);

        next.clear();
        prev.clear();

        return val;
    }

    std::optional<long> sscanner::getNextLong(int base) {
        if (!hasNext()) {
            return std::nullopt;
        } 

        curPos = next.tokenEnd;
        tokenEnd = next.tokenEnd;
        tokenStart = next.tokenStart;

        std::optional<long> val = internal::getAs<long>(next.token, base);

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

        std::optional<long> val = internal::getAs<long>(prev.token, base);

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

        std::optional<unsigned long> val = internal::getAs<unsigned long>(next.token, base);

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

        std::optional<unsigned long> val = internal::getAs<unsigned long>(prev.token, base);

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

        std::optional<long long> val = internal::getAs<long long>(next.token, base);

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

        std::optional<long long> val = internal::getAs<long long>(prev.token, base);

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

        std::optional<unsigned long long> val = internal::getAs<unsigned long long>(next.token, base);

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

        std::optional<unsigned long long> val = internal::getAs<unsigned long long>(prev.token, base);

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

        std::optional<float> val = internal::getAs<float>(next.token);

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

        std::optional<float> val = internal::getAs<float>(prev.token);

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

        std::optional<double> val = internal::getAs<double>(next.token);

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

        std::optional<double> val = internal::getAs<double>(prev.token);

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

        std::optional<long double> val = internal::getAs<long double>(next.token);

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

        std::optional<long double> val = internal::getAs<long double>(prev.token);

        next.clear();
        prev.clear();

        return val;
    }
}