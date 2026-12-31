#pragma once

#ifndef SCANPP_DATA_STRUCTS_H
#define SCANPP_DATA_STRUCTS_H

#include <string>

namespace scanpp::internal {
    struct Token {
        size_t first = -1;
        size_t last = -1;
        std::string token = "";

        constexpr bool empty() noexcept { return token.empty(); }
        constexpr void clear() noexcept { token.clear(); }
        constexpr void push_back(char c) { token.push_back(c); }
        constexpr size_t size() const noexcept { return token.size(); }
        constexpr std::string::iterator begin() noexcept { return token.begin(); }
        constexpr std::string::iterator end() noexcept { return token.end(); }
    };

    struct Line {
        bool valid = false;
        size_t lineStart = 0;
        size_t lineEnd = 0;
        std::string line = "";

        constexpr bool empty() noexcept { return line.empty(); }
        constexpr void clear() noexcept { line.clear(); }
        constexpr void invalidate() noexcept { valid = false; line.clear(); }
        constexpr void push_back(char c) { line.push_back(c); }
        constexpr void pop_back() { line.pop_back(); }
        constexpr char& back() noexcept { return line.back(); }
        constexpr size_t size() const noexcept { return line.size(); }
        constexpr std::string::iterator begin() noexcept { return line.begin(); }
        constexpr std::string::iterator end() noexcept { return line.end(); }
    };
}

#endif