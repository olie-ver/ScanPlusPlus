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