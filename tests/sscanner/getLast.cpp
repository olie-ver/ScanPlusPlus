#include <testpp/testpp.hpp>

#include "../../include/sscanner.hpp"
#include <iostream>

TEST(sscanner, getLast) {
    std::string str1 = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Integer egestas.";
    scanpp::sscanner scan1(str1);
    ASSERT_EQ(scan1.getLast(), "egestas.");
    ASSERT_EQ(scan1.tellg(), 65);

    std::string_view str2 = "Nam feugiat, nisi ut cursus.";
    scanpp::sscanner scan2(str2);
    ASSERT_EQ(scan2.getLast(), "cursus.");
    ASSERT_EQ(scan2.tellg(), 21);

    const char* str3 = "Quisque at sagittis massa, sit amet finibus.";
    scanpp::sscanner scan3(str3);
    ASSERT_EQ(scan3.getLast(), "finibus.");
    ASSERT_EQ(scan3.tellg(), 36);

    std::array<char, 10> str4 = {'L', 'o', 'r', 'e', 'm', ' ', 'l', 'e', 'o', '.'};
    scanpp::sscanner scan4(str4);
    ASSERT_EQ(scan4.getLast(), "leo.");
    ASSERT_EQ(scan4.tellg(), 6);

    char str5[] = {'L', 'o', 'r', 'e', 'm', ' ', 'l', 'e', 'o', '.', '\0'};
    scanpp::sscanner scan5(str5);
    ASSERT_EQ(scan5.getLast(), "leo.");
    ASSERT_EQ(scan5.tellg(), 6);

    char str6[] = {'\0', 'L', 'o', 'r', 'e', 'm', ' ', 'l', 'e', 'o', '.', '\0'};
    scanpp::sscanner scan6(str6);
    ASSERT_EQ(scan6.getLast(), "");

    std::string str7 = "Hi there .";
    scanpp::sscanner scan7(str7);
    ASSERT_EQ(scan7.getLast(), ".");
}

TEST(sscanner, getLastResetsPosition) {
    std::string str1 = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Integer egestas.";
    scanpp::sscanner scan1(str1);
    ASSERT_EQ(scan1.getLast(), "egestas.");
    ASSERT_EQ(scan1.getPrev(), "Integer");
    ASSERT_EQ(scan1.getPrev(), "elit.");

    ASSERT_EQ(scan1.getLast(), "egestas.");
    ASSERT_EQ(scan1.getPrev(), "Integer");
    ASSERT_EQ(scan1.getPrev(), "elit.");
}

TEST(sscanner, getLastHandlesWhiteSpaceBack) {
    std::string str1 = "     Lorem        ipsum       dolor sit amet, consectetur adipiscing elit. Integer egestas.          ";
    scanpp::sscanner scan1(str1);
    ASSERT_EQ(scan1.getLast(), "egestas.");
}

TEST(sscanner, getLastHandlesAllWhiteSpace) {
    std::string str(50, ' ');
    scanpp::sscanner sscanner(str);
    ASSERT_EQ(sscanner.getLast(), "");
}