#include <testpp/testpp.hpp>
#include <iostream>
#include "../split.hpp"

#include "../../include/scanpp/fscanner.hpp"

TEST(fscanner, getNextLine) {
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
                EXPECT_EQ(scanner.getNextLine(), line);
            }
            EXPECT_EQ(scanner.getNextLine(), "");
        }
    }
}

TEST(fscanner, getPrevLine) {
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
            
            for (const auto& l : lines) {
                EXPECT_EQ(scanner.getPrevLine(), l);
            }
            EXPECT_EQ(scanner.getPrevLine(), "");
        }
    }
}

TEST(fscanner, hasNextLine) {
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
                EXPECT_TRUE(scanner.hasNextLine());
                EXPECT_EQ(scanner.getNextLine(), line);
            }
            EXPECT_FALSE(scanner.hasNextLine());
            EXPECT_EQ(scanner.getNextLine(), "");
        }
    }
}

TEST(fscanner, hasPrevLine) {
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
            
            for (const auto& l : lines) {
                EXPECT_TRUE(scanner.hasPrevLine());
                EXPECT_EQ(scanner.getPrevLine(), l);
            }
            EXPECT_FALSE(scanner.hasPrevLine());
            EXPECT_EQ(scanner.getPrevLine(), "");
        }
    }
}

TEST(fscanner, peekNextLine) {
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
                EXPECT_TRUE(scanner.hasNextLine());
                EXPECT_EQ(scanner.peekNextLine(), line);
                EXPECT_EQ(scanner.getNextLine(), line);
            }
            EXPECT_FALSE(scanner.hasNextLine());
            EXPECT_EQ(scanner.peekNextLine(), "");
            EXPECT_EQ(scanner.getNextLine(), "");
        }
    }
}

TEST(fscanner, peekPrevLine) {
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
            
            for (const auto& l : lines) {
                EXPECT_TRUE(scanner.hasPrevLine());
                EXPECT_EQ(scanner.peekPrevLine(), l);
                EXPECT_EQ(scanner.getPrevLine(), l);
            }
            EXPECT_FALSE(scanner.hasPrevLine());
            EXPECT_EQ(scanner.peekPrevLine(), "");
            EXPECT_EQ(scanner.getPrevLine(), "");
        }
    }
}
