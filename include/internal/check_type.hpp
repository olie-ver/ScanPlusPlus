#pragma once

#ifndef SCANPP_CHECK_TYPE_H
#define SCANPP_CHECK_TYPE_H

#include "data_structs.hpp"

#include <algorithm>
#include <optional>
#include <limits>

namespace scanpp::internal {
    template <typename T, typename Parser>
    inline std::optional<T> parseToken(const std::string& token, Parser parser) {
        try {
            size_t pos = 0;
            T value = parser(token, &pos);

            if (pos != token.size()) {
                return std::nullopt;
            }
            return value;
        } catch (...) {
            return std::nullopt;
        }
    }

    inline std::pair<bool, bool> isBool(std::string& token) {
        size_t size = std::min(token.size(), 6UL); //6 is the number of characters in "false"
        std::transform(token.begin(), token.begin() + size, token.begin(), [](unsigned char c) { return std::towlower(c); });

        if (token == "t" || token == "1" || token == "true") {
            return std::make_pair<bool, bool>(true, true);
        } else if (token == "f" || token == "0" || token == "false") {
            return std::make_pair<bool, bool>(true, false);
        }
        return std::make_pair<bool, bool>(false, false);
    }

    template <typename T>
    requires requires (T val) { std::is_fundamental_v<T>; }
    inline std::optional<T> getNextAs(const std::string& token, const size_t base = 0) {
        if (typeid(T) == typeid(bool)) {
            size_t size = std::min(token.size(), 6UL); //6 is the number of characters in "false"

            std::string tokenCopy(token.begin(), token.begin() + size);
            std::transform(tokenCopy.begin(), tokenCopy.begin() + size, tokenCopy.begin(), [](unsigned char c) { return std::towlower(c); });

            if (tokenCopy == "t" || tokenCopy == "true") {
                return true;
            } else if (tokenCopy == "f" || tokenCopy == "false") {
                return false;
            } else {
                try {
                    size_t pos = 0;
                    T value = static_cast<bool>(std::stoull(tokenCopy, &pos, base));

                    if (pos != tokenCopy.size()) {
                        return std::nullopt;
                    }

                    return value;
                } catch (...) {
                    return std::nullopt;
                }
            }
        } else if constexpr (std::is_integral_v<T>) {
            if constexpr (std::is_unsigned_v<T>) {
                if (token.starts_with('-')) {
                    return std::nullopt;
                }

                try {
                    size_t pos = 0;
                    unsigned long long value = std::stoull(token, &pos, base);

                    if (pos != token.size()) {
                        return std::nullopt;
                    }

                    if (value > std::numeric_limits<T>::max()) {
                        return std::nullopt;
                    }

                    return static_cast<T>(value);
                } catch (...) {
                    return std::nullopt;
                }
            }

            try {
                size_t pos = 0;
                long long value = std::stoll(token, &pos, base);

                if (pos != token.size()) {
                    return std::nullopt;
                }

                if (value > std::numeric_limits<T>::max() || value < std::numeric_limits<T>::min()) {
                    return std::nullopt;
                }

                return static_cast<T>(value);
            } catch (...) {
                return std::nullopt;
            }
        } else if constexpr (std::is_floating_point_v<T>) {
            try {
                size_t pos = 0;
                long double value = std::stold(token, &pos);

                if (pos != token.size()) {
                    return std::nullopt;
                }

                return static_cast<T>(value);
            } catch (...) {
                return std::nullopt;
            }
        } else {
            throw std::string("Unknown/unparsable type: ") + typeid(T).name();
        }
    }
}

#endif