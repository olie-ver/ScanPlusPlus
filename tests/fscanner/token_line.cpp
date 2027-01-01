#include <testpp/testpp.hpp>
#include <iostream>

#include "../split.hpp"
#include "../../include/scanpp/fscanner.hpp"

TEST(fscanner, getNextToken_Line) {
    std::ifstream stream;
    scanpp::fscanner scanner;
    std::string line;

    std::filesystem::directory_iterator iter("tests/fscanner/files");

    for (const auto& file : iter) {
        if (file.path().extension() == ".txt") {
            stream.close();
            stream.clear();
            stream.open(file.path());
            scanner.swap(file.path());

            while (std::getline(stream, line)) {
                std::vector<std::string> tokens = split(line);

                if (tokens.size() > 0) {
                    for (size_t i = 0; i < tokens.size() - 1; i++) {
                        ASSERT_EQ(scanner.getNext(), tokens[i]);
                    }
                    ASSERT_EQ(scanner.getNextLine(), line);
                }
            }
        }
    }
}

TEST(fscanner, getPrevToken_Line) {
    std::ifstream stream;
    scanpp::fscanner scanner;
    std::string line;
    std::vector<std::string> lines;

    std::filesystem::directory_iterator iter("tests/fscanner/files");

    for (const auto& file : iter) {
        if (file.path().extension() == ".txt") {
            lines.clear();
            stream.close();
            stream.clear();
            stream.open(file.path());
            scanner.swap(file.path());
            scanner.seekg(0, std::ios::end);

            while (std::getline(stream, line)) {
                lines.push_back(line);
            }
            std::reverse(lines.begin(), lines.end());

            for (size_t i = 0; i < lines.size(); i++) {
                std::vector<std::string> tokens = split(lines[i]);
                std::reverse(tokens.begin(), tokens.end());

                if (tokens.size() > 0) {
                    for (size_t j = 0; j < tokens.size() - 1; j++) {
                        EXPECT_EQ(scanner.getPrev(), tokens[j]);
                    }
                    EXPECT_EQ(scanner.getPrevLine(), lines[i]);
                }
            }
        }
    }
}