#pragma once

#ifndef SCANPP_DATA_STRUCTS_H
#define SCANPP_DATA_STRUCTS_H

#include <string>

namespace scanpp::internal {
    struct Token {
        size_t tokenStart = -1;
        size_t tokenEnd = -1;
        std::string token = "";

        constexpr bool empty() noexcept { return token.empty(); }
        constexpr void clear() noexcept { token.clear(); }
        constexpr void push_back(char c) { token.push_back(c); }
    };

    struct Line {
        bool valid = false;
        size_t lineStart = 0;
        size_t lineEnd = 0;
        std::string line = "";

        constexpr void invalidate() noexcept { valid = false; line.clear(); }
        constexpr void push_back(char c) { line.push_back(c); }
    };
}

#endif