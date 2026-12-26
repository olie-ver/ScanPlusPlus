#pragma once

#include <string>
#include <vector>

inline std::vector<std::string> split(std::string& buffer) {
    std::vector<std::string> tokens;
    std::string token;
    for (size_t i = 0; i < buffer.size(); i++) {

        if (std::iswspace(buffer[i])) {
            if (!token.empty()) {
                tokens.push_back(token);
                token.clear();
            }
        } else {
            token.push_back(buffer[i]);
        }
    }

    if (!token.empty()) {
        tokens.push_back(token);
    }

    return tokens;
}

// Source - https://stackoverflow.com/a/59267272
// Posted by Oleksandr Kozlov, modified by community. See post 'Timeline' for change history
// Retrieved 2026-12-26, License - CC BY-SA 4.0
inline std::vector<std::string> newline_split(const std::string& str)
{
    auto result = std::vector<std::string>{};
    auto ss = std::stringstream{str};

    for (std::string line; std::getline(ss, line, '\n');)
        result.push_back(line);

    return result;
}