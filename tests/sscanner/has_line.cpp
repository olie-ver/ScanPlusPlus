#include <testpp/testpp.hpp>
#include <iostream>

#include "../../include/scanpp/sscanner.hpp"

TEST(sscanner, hasNextLine) {
    std::string str = "";
    scanpp::sscanner scanner(str);

    EXPECT_FALSE(scanner.hasNextLine());

    str = "One Line ahahaha";
    scanner.swap(str);
    EXPECT_TRUE(scanner.hasNextLine());

    str = "One line ahahaha\r\nTwo lines ahahaha";
    scanner.swap(str);
    EXPECT_TRUE(scanner.hasNextLine());
    EXPECT_EQ(scanner.getNextLine(), "One line ahahaha");
    EXPECT_TRUE(scanner.hasNextLine());
    EXPECT_EQ(scanner.getNextLine(), "Two lines ahahaha");
    EXPECT_FALSE(scanner.hasNextLine());
}

TEST(sscanner, hasPrevLine) {
    std::string str = "";
    scanpp::sscanner scanner(str);

    EXPECT_FALSE(scanner.hasPrevLine());
    scanner.seekg(0, std::ios::end);
    EXPECT_FALSE(scanner.hasPrevLine());

    str = "\r\n";
    scanner.swap(str);
    scanner.seekg(0, std::ios::end);
    EXPECT_TRUE(scanner.hasPrevLine());
    EXPECT_EQ(scanner.getPrevLine(), "");
    EXPECT_FALSE(scanner.hasPrevLine());
}

TEST(sscanner, peekNextLine) {
    std::string str = "";
    scanpp::sscanner scanner(str);

    EXPECT_FALSE(scanner.hasNextLine());
    EXPECT_EQ(scanner.peekNextLine(), "");

    str = "One Line ahahaha";
    scanner.swap(str);
    EXPECT_TRUE(scanner.hasNextLine());
    EXPECT_EQ(scanner.peekNextLine(), "One Line ahahaha");
    EXPECT_EQ(scanner.tellg(), 0);

    str = "One line ahahaha\r\nTwo lines ahahaha";
    scanner.swap(str);
    EXPECT_TRUE(scanner.hasNextLine());
    EXPECT_EQ(scanner.peekNextLine(), "One line ahahaha");
    EXPECT_EQ(scanner.tellg(), 0);
    EXPECT_EQ(scanner.getNextLine(), "One line ahahaha");

    size_t curPos = scanner.tellg();

    EXPECT_TRUE(scanner.hasNextLine());
    EXPECT_EQ(scanner.peekNextLine(), "Two lines ahahaha");
    EXPECT_EQ(scanner.tellg(), curPos);

    EXPECT_EQ(scanner.getNextLine(), "Two lines ahahaha");
    EXPECT_FALSE(scanner.hasNextLine());
}

TEST(sscanner, peekPrevLine) {
    std::string str = "";
    scanpp::sscanner scanner(str);

    EXPECT_FALSE(scanner.hasPrevLine());
    scanner.seekg(0, std::ios::end);
    EXPECT_FALSE(scanner.hasPrevLine());

    str = "\r\n";
    scanner.swap(str);
    scanner.seekg(0, std::ios::end);
    EXPECT_TRUE(scanner.hasPrevLine());
    EXPECT_EQ(scanner.peekPrevLine(), "");
    EXPECT_EQ(scanner.tellg(), 2);
    EXPECT_EQ(scanner.getPrevLine(), "");
    EXPECT_FALSE(scanner.hasPrevLine());
}