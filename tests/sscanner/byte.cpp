#include <testpp/testpp.hpp>
#include <iostream>

#include "../../include/scanpp/sscanner.hpp"

TEST(sscanner, hasNextByte) {
    std::string str = "";
    scanpp::sscanner scanner(str);
    ASSERT_FALSE(scanner.hasNextByte());

    str = "hi";
    scanner.swap(str);
    ASSERT_TRUE(scanner.hasNextByte());
    scanner.seekg(1, std::ios::cur);
    ASSERT_TRUE(scanner.hasNextByte());
    ASSERT_EQ(scanner.tellg(), 1);
    scanner.seekg(0, std::ios::end);
    ASSERT_FALSE(scanner.hasNextByte());
}

TEST(sscanner, getNextByte) {
    std::string str = "";
    scanpp::sscanner scanner(str);
    ASSERT_EQ(scanner.getNextByte(), std::byte{0});

    str = "hello there my friend";
    scanner.swap(str);
    for (size_t i = 0; i < str.size(); i++) {
        ASSERT_EQ(scanner.getNextByte(), std::byte{static_cast<unsigned char>(str[i])});
        ASSERT_EQ(scanner.tellg(), i + 1);
    }
    ASSERT_EQ(scanner.getNextByte(), std::byte{0});
}

TEST(sscanner, hasPrevByte) {
    std::string str = "";
    scanpp::sscanner scanner(str);
    ASSERT_FALSE(scanner.hasPrevByte());

    str = "hi";
    scanner.swap(str);
    ASSERT_FALSE(scanner.hasPrevByte());
    scanner.seekg(1, std::ios::cur);
    ASSERT_TRUE(scanner.hasPrevByte());
    ASSERT_EQ(scanner.tellg(), 1);
    scanner.seekg(0, std::ios::end);
    ASSERT_TRUE(scanner.hasPrevByte());
}

TEST(sscanner, getPrevByte) {
    std::string str = "";
    scanpp::sscanner scanner(str);
    ASSERT_EQ(scanner.getPrevByte(), std::byte{0});

    str = "hello there my friend";
    scanner.swap(str);
    scanner.seekg(0, std::ios::end);
    for (size_t i = str.size(); i != 0; i--) {
        ASSERT_EQ(scanner.getPrevByte(), std::byte{static_cast<unsigned char>(str[i - 1])});
        ASSERT_EQ(scanner.tellg(), i - 1);
    }
    ASSERT_EQ(scanner.getPrevByte(), std::byte{0});
}

TEST(sscanner, peekPrevByte) {
    std::string str = "";
    scanpp::sscanner scanner(str);
    ASSERT_EQ(scanner.getPrevByte(), std::byte{0});

    str = "hello there my friend";
    scanner.swap(str);
    scanner.seekg(0, std::ios::end);
    for (size_t i = str.size(); i != 0; i--) {
        ASSERT_EQ(scanner.peekPrevByte(), std::byte{static_cast<unsigned char>(str[i - 1])});
        ASSERT_EQ(scanner.getPrevByte(), std::byte{static_cast<unsigned char>(str[i - 1])});
        ASSERT_EQ(scanner.tellg(), i - 1);
    }
    ASSERT_EQ(scanner.getPrevByte(), std::byte{0});
}

TEST(sscanner, mixByte) {
    std::string str = "hello there my friend";
    scanpp::sscanner scanner(str);

    /*
        CP  | NB |  PB
        0   |   h|  Ø
        1   |   e|  h
        2   |   l|  e
        3   |   l|  l
        4   |   o|  l
        5   | ' '|  o
        6   |   t|  ' '
        ...   ...   ...
        19  |   n|  e
        20  |   d|  n
        21  |   Ø|  d 
    */
    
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