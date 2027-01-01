#include <testpp/testpp.hpp>
#include "../split.hpp"
#include <iostream>

#include <filesystem>

#include "../../include/scanpp/fscanner.hpp"

TEST(fscanner, getNext) {
    std::filesystem::directory_iterator iter("tests/fscanner/files");

    scanpp::fscanner scanner;
    std::string str;
    std::ifstream stream;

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

            std::vector<std::string> tokens = split(str);

            for (const auto& token : tokens) {
                EXPECT_EQ(scanner.getNext(), token);
            }
            EXPECT_EQ(scanner.getNext(), "");
        }
    }
}

TEST(fscanner, getPrev) {
    std::filesystem::directory_iterator iter("tests/fscanner/files");

    scanpp::fscanner scanner;
    std::string str;
    std::ifstream stream;

    for (const auto& file : iter) {
        if (file.path().extension() == ".txt") {
            stream.close();
            stream.clear();
            stream.open(file.path(), std::ios::ate);
            scanner.swap(file.path());
            scanner.seekg(0, std::ios::end);

            ASSERT_EQ(scanner.size(), stream.tellg());
            stream.seekg(0);

            str.resize(scanner.size());
            stream.read(str.data(), scanner.size());

            std::vector<std::string> tokens = split(str);
            std::reverse(tokens.begin(), tokens.end());

            for (const auto& token : tokens) {
                EXPECT_EQ(scanner.getPrev(), token);
            }
            EXPECT_EQ(scanner.getPrev(), "");
        }
    }
}

TEST(fscanner, hasNext) {
    std::filesystem::directory_iterator iter("tests/fscanner/files");

    scanpp::fscanner scanner;
    std::string str;
    std::ifstream stream;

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

            std::vector<std::string> tokens = split(str);

            for (const auto& token : tokens) {
                EXPECT_TRUE(scanner.hasNext());
                EXPECT_EQ(scanner.getNext(), token);
            }
            EXPECT_FALSE(scanner.hasNext());
            EXPECT_EQ(scanner.getNext(), "");
        }
    }
}

TEST(fscanner, hasPrev) {
    std::filesystem::directory_iterator iter("tests/fscanner/files");

    scanpp::fscanner scanner;
    std::string str;
    std::ifstream stream;

    for (const auto& file : iter) {
        if (file.path().extension() == ".txt") {
            stream.close();
            stream.clear();
            stream.open(file.path(), std::ios::ate);
            scanner.swap(file.path());
            scanner.seekg(0, std::ios::end);

            ASSERT_EQ(scanner.size(), stream.tellg());
            stream.seekg(0);

            str.resize(scanner.size());
            stream.read(str.data(), scanner.size());

            std::vector<std::string> tokens = split(str);
            std::reverse(tokens.begin(), tokens.end());

            for (const auto& token : tokens) {
                EXPECT_TRUE(scanner.hasPrev());
                EXPECT_EQ(scanner.getPrev(), token);
            }
            EXPECT_FALSE(scanner.hasPrev());
            EXPECT_EQ(scanner.getPrev(), "");
        }
    }
}

TEST(fscanner, peekNext) {
    std::filesystem::directory_iterator iter("tests/fscanner/files");

    scanpp::fscanner scanner;
    std::string str;
    std::ifstream stream;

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

            std::vector<std::string> tokens = split(str);

            for (const auto& token : tokens) {
                EXPECT_TRUE(scanner.hasNext());
                EXPECT_EQ(scanner.peekNext(), token);
                EXPECT_EQ(scanner.getNext(), token);
            }
            EXPECT_FALSE(scanner.hasNext());
            EXPECT_EQ(scanner.peekNext(), "");
            EXPECT_EQ(scanner.getNext(), "");
        }
    }
}

TEST(fscanner, peekPrev) {
    std::filesystem::directory_iterator iter("tests/fscanner/files");

    scanpp::fscanner scanner;
    std::string str;
    std::ifstream stream;

    for (const auto& file : iter) {
        if (file.path().extension() == ".txt") {
            stream.close();
            stream.clear();
            stream.open(file.path(), std::ios::ate);
            scanner.swap(file.path());
            scanner.seekg(0, std::ios::end);

            ASSERT_EQ(scanner.size(), stream.tellg());
            stream.seekg(0);

            str.resize(scanner.size());
            stream.read(str.data(), scanner.size());

            std::vector<std::string> tokens = split(str);
            std::reverse(tokens.begin(), tokens.end());

            for (const auto& token : tokens) {
                EXPECT_TRUE(scanner.hasPrev());
                EXPECT_EQ(scanner.peekPrev(), token);
                EXPECT_EQ(scanner.getPrev(), token);
            }
            EXPECT_FALSE(scanner.hasPrev());
            EXPECT_EQ(scanner.peekPrev(), "");
            EXPECT_EQ(scanner.getPrev(), "");
        }
    }
}
