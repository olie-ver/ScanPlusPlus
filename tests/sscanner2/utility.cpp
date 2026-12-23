#include <testpp/testpp.hpp>
#include <iostream>

#define SCANPP_DEBUG
#include "../../include/sscanner2.hpp"

TEST(sscanner, constructor) {
    std::string str = "";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(scanner.size(), str.size());
    ASSERT_EQ(scanner.tellg(), 0);
    scanner.seekg(100);
    ASSERT_EQ(scanner.tellg(), 0);

    str = "Awesome sauce";
    scanpp::sscanner scanner2(str);
    ASSERT_EQ(scanner2.size(), str.size());
    ASSERT_EQ(scanner2.tellg(), 0);
    scanner2.seekg(100);
    ASSERT_EQ(scanner2.tellg(), str.size());
}

TEST(sscanner, swap) {
    std::string str = "";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(scanner.size(), str.size());
    ASSERT_EQ(scanner.tellg(), str.size());
    scanner.seekg(100);
    ASSERT_EQ(scanner.tellg(), 0);

    std::string str2 = "ALOE ALOE ALOE";
    scanner.swap(str2);
    ASSERT_EQ(scanner.tellg(), 0);
    ASSERT_EQ(scanner.size(), str2.size());
    scanner.seekg(5);
    ASSERT_EQ(scanner.tellg(), 5);
}

TEST(sscanner, size) {
    std::string str = "";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(scanner.size(), 0);

    std::string str2 = "ALOE ALOE ALOE";
    scanner.swap(str2);
    ASSERT_EQ(scanner.size(), 14);

    std::string str3 = "I want to open My Little Pony cards. I wish I had money";
    scanner.swap(str3);
    ASSERT_EQ(scanner.size(), 55);
}

TEST(sscanner, seekg) {
    std::string str = "";
    scanpp::sscanner scanner(str);
    ASSERT_EQ(scanner.size(), 0);
    scanner.seekg(-5);
    ASSERT_EQ(scanner.tellg(), 0);

    str = "ALOE ALOE ALOE";
    scanner.swap(str);
    scanner.seekg(0);
    ASSERT_EQ(scanner.tellg(), 0);
    scanner.seekg(0, std::ios::end);
    ASSERT_EQ(scanner.tellg(), scanner.size());
    scanner.seekg(-5, std::ios::cur);
    ASSERT_EQ(scanner.tellg(), scanner.size() - 5);
    scanner.seekg(-1000000, std::ios::beg);
    ASSERT_EQ(scanner.tellg(), 0);

    str = "I want to open My Little Pony cards. I wish I had money";
    scanner.swap(str);
    scanner.seekg(0, std::ios::cur);
    ASSERT_EQ(scanner.tellg(), 0);
    scanner.seekg(150, std::ios::end);
    ASSERT_EQ(scanner.tellg(), 55);
    scanner.seekg(55, std::ios::beg);
    ASSERT_EQ(scanner.tellg(), 55);
}