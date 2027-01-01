#include <testpp/testpp.hpp>
#include <iostream>

#include "../../include/scanpp/fscanner.hpp"

TEST(fscanner, getNextByte) {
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

            for (size_t i = 0; i < str.size(); i++) {
                ASSERT_EQ(scanner.getNextByte(), std::byte{static_cast<unsigned char>(str[i])});
            }
            ASSERT_EQ(scanner.getNextByte(), std::byte{0});
        }
    }
}

TEST(fscanner, getPrevByte) {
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
            scanner.seekg(0, std::ios::end);

            str.resize(scanner.size());
            stream.read(str.data(), scanner.size());
            std::reverse(str.begin(), str.end());

            for (size_t i = 0; i < str.size(); i++) {
                ASSERT_EQ(scanner.getPrevByte(), std::byte{static_cast<unsigned char>(str[i])});
            }
            ASSERT_EQ(scanner.getPrevByte(), std::byte{0});
        }
    }
}

TEST(fscanner, mixByte) {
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

            for (size_t i = 0; i != str.size() + 1; i++) {
                scanner.seekg(i);
                if (i != str.size()) {
                    ASSERT_EQ(scanner.getNextByte(), std::byte{static_cast<unsigned char>(str[i])});
                } else {
                    ASSERT_EQ(scanner.getNextByte(), std::byte{0});
                }

                scanner.seekg(i);

                if (i == 0) {
                    ASSERT_EQ(scanner.getPrevByte(), std::byte{0});
                } else {
                    ASSERT_EQ(scanner.getPrevByte(), std::byte{static_cast<unsigned char>(str[i - 1])});
                }

                scanner.seekg(i);
                
                if (i != str.size()) {
                    ASSERT_EQ(scanner.getNextByte(), std::byte{static_cast<unsigned char>(str[i])});
                } else {
                    ASSERT_EQ(scanner.getNextByte(), std::byte{0});
                }
            }
        }
    }
}

TEST(fscanner, hasNextByte) {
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

            for (size_t i = 0; i < str.size(); i++) {
                ASSERT_TRUE(scanner.hasNextByte());
                ASSERT_EQ(scanner.getNextByte(), std::byte{static_cast<unsigned char>(str[i])});
            }
            ASSERT_FALSE(scanner.hasNextByte());
            ASSERT_EQ(scanner.getNextByte(), std::byte{0});
        }
    }
}

TEST(fscanner, hasPrevByte) {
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
            scanner.seekg(0, std::ios::end);

            str.resize(scanner.size());
            stream.read(str.data(), scanner.size());
            std::reverse(str.begin(), str.end());

            for (size_t i = 0; i < str.size(); i++) {
                ASSERT_TRUE(scanner.hasPrevByte());
                ASSERT_EQ(scanner.getPrevByte(), std::byte{static_cast<unsigned char>(str[i])});
            }
            ASSERT_FALSE(scanner.hasPrevByte());
            ASSERT_EQ(scanner.getPrevByte(), std::byte{0});
        }
    }
}

TEST(fscanner, peekNextByte) {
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

            for (size_t i = 0; i < str.size(); i++) {
                ASSERT_TRUE(scanner.hasNextByte());
                ASSERT_EQ(scanner.peekNextByte(), std::byte{static_cast<unsigned char>(str[i])});
                ASSERT_EQ(scanner.getNextByte(), std::byte{static_cast<unsigned char>(str[i])});
            }
            ASSERT_FALSE(scanner.hasNextByte());
            ASSERT_EQ(scanner.peekNextByte(), std::byte{0});
            ASSERT_EQ(scanner.getNextByte(), std::byte{0});
        }
    }
}

TEST(fscanner, peekPrevByte) {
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
            scanner.seekg(0, std::ios::end);

            str.resize(scanner.size());
            stream.read(str.data(), scanner.size());
            std::reverse(str.begin(), str.end());

            for (size_t i = 0; i < str.size(); i++) {
                size_t curPos = scanner.tellg();
                ASSERT_TRUE(scanner.hasPrevByte());
                ASSERT_EQ(scanner.tellg(), curPos);
                curPos = scanner.tellg();
                EXPECT_EQ(scanner.peekPrevByte(), std::byte{static_cast<unsigned char>(str[i])}); //Why does this fail make the tests fail?
                ASSERT_EQ(scanner.tellg(), curPos);
                EXPECT_EQ(scanner.getPrevByte(), std::byte{static_cast<unsigned char>(str[i])});
            }
            ASSERT_FALSE(scanner.hasPrevByte());
            ASSERT_EQ(scanner.peekPrevByte(), std::byte{0});
            ASSERT_EQ(scanner.getPrevByte(), std::byte{0});
        }
    }
}