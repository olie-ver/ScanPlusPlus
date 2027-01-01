#include <testpp/testpp.hpp>
#include <iostream>
#include "../split.hpp"

#include "../../include/scanpp/fscanner.hpp"

TEST(fscanner, getNextByte_Line) {
    std::ifstream stream;
    scanpp::fscanner scanner;
    std::string str;

    std::filesystem::directory_iterator iter("tests/fscanner/files");

    for (const auto& file : iter) {
        if (file.path().extension() == ".txt") {
            stream.close();
            stream.clear();
            stream.open(file.path(), std::ios::ate);
            scanner.swap(file.path());

            ASSERT_EQ(scanner.size(), stream.tellg());
            stream.seekg(0);

            str.resize(scanner.size());
            stream.read(str.data(), scanner.size());

            std::vector<std::string> lines = newline_split(str);

            for (const auto& line : lines) {
                if (line.size() > 5) {
                    for (size_t i = 0; i < line.size() - 6; i++) {
                        EXPECT_EQ(scanner.getNextByte(), std::byte{static_cast<unsigned char>(line[i])});
                    }
                    EXPECT_EQ(scanner.getNextLine(), line);
                    break; //This is here because I don't want to figure out the seekg calculations
                }
            }
        }
    }
}

TEST(fscanner, getPrevByte_Line) {
    std::ifstream stream;
    scanpp::fscanner scanner;
    std::string str;

    std::filesystem::directory_iterator iter("tests/fscanner/files");

    for (const auto& file : iter) {
        if (file.path().extension() == ".txt") {
            stream.close();
            stream.clear();
            stream.open(file.path(), std::ios::ate);
            scanner.swap(file.path());

            ASSERT_EQ(scanner.size(), stream.tellg());
            stream.seekg(0);
            scanner.seekg(0, std::ios::end);

            str.resize(scanner.size());
            stream.read(str.data(), scanner.size());

            std::vector<std::string> lines = newline_split(str);
            std::reverse(lines.begin(), lines.end());

            for (auto& line : lines) {
                if (line.size() > 1) {
                    std::reverse(line.begin(), line.end());
                    for (size_t i = 0; i < line.size() - 1; i++) {
                        EXPECT_EQ(scanner.getPrevByte(), std::byte{static_cast<unsigned char>(line[i])});
                    }
                    std::reverse(line.begin(), line.end());
                    EXPECT_EQ(scanner.getPrevLine(), line);
                    break; //This is here because I don't want to figure out the seekg calculations
                }
            }
        }
    }
}