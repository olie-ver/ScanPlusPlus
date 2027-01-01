#include <testpp/testpp.hpp>
#include <iostream>

#include "../../include/scanpp/sscanner.hpp"

TEST(sscanner, peekNext) {
    std::string str = "Super duper puper luper";
    scanpp::sscanner scanner(str);
    
    ASSERT_EQ(scanner.peekNext(), "Super");
    ASSERT_EQ(scanner.tellg(), 0);
    ASSERT_EQ(scanner.getNext(), "Super");
    ASSERT_EQ(scanner.tellg(), 5);
    ASSERT_EQ(scanner.peekNext(), "duper");
    ASSERT_EQ(scanner.tellg(), 5);
    ASSERT_EQ(scanner.getNext(), "duper");
    ASSERT_EQ(scanner.tellg(), 11);
    ASSERT_EQ(scanner.peekNext(), "puper");
    ASSERT_EQ(scanner.tellg(), 11);
    ASSERT_EQ(scanner.getNext(), "puper");
    ASSERT_EQ(scanner.tellg(), 17);
    ASSERT_EQ(scanner.peekNext(), "luper");
    ASSERT_EQ(scanner.tellg(), 17);
    ASSERT_EQ(scanner.getNext(), "luper");
    ASSERT_EQ(scanner.peekNext(), "");
}

TEST(sscanner, peekPrev) {
    std::string str = "When does the new Paper Mario come out?";
    scanpp::sscanner scanner(str);
    ASSERT_EQ(scanner.peekPrev(), "");
    ASSERT_EQ(scanner.getNext(), "When");
    ASSERT_EQ(scanner.peekPrev(), "");
    ASSERT_EQ(scanner.getNext(), "does");
    ASSERT_EQ(scanner.peekPrev(), "When");
    ASSERT_EQ(scanner.peekPrev(), "When");

    scanner.seekg(12);
    ASSERT_EQ(scanner.peekPrev(), "the");
}

TEST(sscanner, hasNext) {
    std::string str = "";
    scanpp::sscanner scanner(str);
    ASSERT_FALSE(scanner.hasNext());

    str = "Will this library even be useful?";
    scanner.swap(str);
    ASSERT_TRUE(scanner.hasNext());
    ASSERT_EQ(scanner.peekNext(), "Will");
    ASSERT_EQ(scanner.getNext(), "Will");

    ASSERT_TRUE(scanner.hasNext());
    scanner.seekg(0, std::ios::end);
    ASSERT_FALSE(scanner.hasNext());
    ASSERT_EQ(scanner.getPrev(), "useful?");
    ASSERT_FALSE(scanner.hasNext());
}

TEST(sscanner, hasPrev) {
    std::string str = "";
    scanpp::sscanner scanner(str);
    ASSERT_FALSE(scanner.hasPrev());

    str = "Will this library even be useful?";
    scanner.swap(str);
    ASSERT_FALSE(scanner.hasPrev());
    scanner.seekg(0, std::ios::end);
    ASSERT_TRUE(scanner.hasPrev());
    ASSERT_EQ(scanner.peekPrev(), "useful?");
    ASSERT_EQ(scanner.getPrev(), "useful?");

    ASSERT_TRUE(scanner.hasPrev());
    ASSERT_EQ(scanner.getPrev(), "be");
    ASSERT_TRUE(scanner.hasPrev());
    ASSERT_EQ(scanner.getPrev(), "even");
}