#pragma once

#ifndef SCANPP_CHECK_TYPE_H
#define SCANPP_CHECK_TYPE_H

#include "data_structs.hpp"

#include <algorithm>
#include <optional>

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
}

#endif