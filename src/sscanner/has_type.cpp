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

        return internal::getAs<bool>(next.token).has_value();
    }

    bool sscanner::hasPrevBool() {
        if (!hasPrev()) {
            return false;
        }

        return internal::getAs<bool>(prev.token).has_value();
    }

    bool sscanner::hasNextShort(int base) {
        if (!hasNext()) {
            return false;
        }

        return internal::getAs<short>(next.token, base).has_value();
    }

    bool sscanner::hasPrevShort(int base) {
        if (!hasPrev()) {
            return false;
        }

        return internal::getAs<short>(prev.token, base).has_value();
    }

    bool sscanner::hasNextUShort(int base) {
        if (!hasNext()) {
            return false;
        }

        return internal::getAs<unsigned short>(next.token, base).has_value();
    }

    bool sscanner::hasPrevUShort(int base) {
        if (!hasPrev()) {
            return false;
        }

        return internal::getAs<unsigned short>(prev.token, base).has_value();
    }

    bool sscanner::hasNextInt(int base) {
        if (!hasNext()) {
            return false;
        }

        return internal::getAs<int>(next.token, base).has_value();
    }

    bool sscanner::hasPrevInt(int base) {
        if (!hasPrev()) {
            return false;
        }

        return internal::getAs<short>(prev.token, base).has_value();
    }

    bool sscanner::hasNextUInt(int base) {
        if (!hasNext()) {
            return false;
        }

        return internal::getAs<unsigned int>(next.token, base).has_value();
    }

    bool sscanner::hasPrevUInt(int base) {
        if (!hasPrev()) {
            return false;
        }

        return internal::getAs<unsigned int>(prev.token, base).has_value();
    }

    bool sscanner::hasNextLong(int base) {
        if (!hasNext()) {
            return false;
        }

        return internal::getAs<long>(next.token, base).has_value();
    }

    bool sscanner::hasPrevLong(int base) {
        if (!hasPrev()) {
            return false;
        }

        return internal::getAs<long>(prev.token, base).has_value();
    }

    bool sscanner::hasNextULong(int base) {
        if (!hasNext()) {
            return false;
        }

        return internal::getAs<unsigned long>(next.token, base).has_value();
    }

    bool sscanner::hasPrevULong(int base) {
        if (!hasPrev()) {
            return false;
        }

        return internal::getAs<unsigned long>(prev.token, base).has_value();
    }

    bool sscanner::hasNextLongLong(int base) {
        if (!hasNext()) {
            return false;
        }

        return internal::getAs<long long>(next.token, base).has_value();
    }

    bool sscanner::hasPrevLongLong(int base) {
        if (!hasPrev()) {
            return false;
        }

        return internal::getAs<long long>(prev.token, base).has_value();
    }

    bool sscanner::hasNextULongLong(int base) {
        if (!hasNext()) {
            return false;
        }

        return internal::getAs<unsigned long long>(next.token, base).has_value();
    }

    bool sscanner::hasPrevULongLong(int base) {
        if (!hasPrev()) {
            return false;
        }

        return internal::getAs<unsigned long long>(prev.token, base).has_value();
    }

    bool sscanner::hasNextFloat() {
        if (!hasNext()) {
            return false;
        }

        return internal::getAs<float>(next.token).has_value();
    }

    bool sscanner::hasPrevFloat() {
        if (!hasPrev()) {
            return false;
        }

        return internal::getAs<float>(prev.token).has_value();
    }

    bool sscanner::hasNextDouble() {
        if (!hasNext()) {
            return false;
        }

        return internal::getAs<double>(next.token).has_value();
    }

    bool sscanner::hasPrevDouble() {
        if (!hasPrev()) {
            return false;
        }

        return internal::getAs<double>(prev.token).has_value();
    }

    bool sscanner::hasNextLongDouble() {
        if (!hasNext()) {
            return false;
        }

        return internal::getAs<long double>(next.token).has_value();
    }

    bool sscanner::hasPrevLongDouble() {
        if (!hasPrev()) {
            return false;
        }

        return internal::getAs<long double>(prev.token).has_value();
    }
}