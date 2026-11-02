#include <testpp/testpp.hpp>

#include "../../include/sscanner.hpp"

TEST(sscanner, getFirst) {
    std::string str1 = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Integer egestas.";
    scanpp::sscanner scan1(str1);
    ASSERT_EQ(scan1.getFirst(), "Lorem");

    std::string_view str2 = "Nam feugiat, nisi ut cursus.";
    scanpp::sscanner scan2(str2);
    ASSERT_EQ(scan2.getFirst(), "Nam");

    const char* str3 = "Quisque at sagittis massa, sit amet finibus.";
    scanpp::sscanner scan3(str3);
    ASSERT_EQ(scan3.getFirst(), "Quisque");

    std::array<char, 10> str4 = {'L', 'o', 'r', 'e', 'm', ' ', 'l', 'e', 'o', '.'};
    scanpp::sscanner scan4(str4);
    ASSERT_EQ(scan4.getFirst(), "Lorem");

    char str5[] = {'L', 'o', 'r', 'e', 'm', ' ', 'l', 'e', 'o', '.', '\0'};
    scanpp::sscanner scan5(str5);
    ASSERT_EQ(scan5.getFirst(), "Lorem");

    char str6[] = {'\0', 'L', 'o', 'r', 'e', 'm', ' ', 'l', 'e', 'o', '.', '\0'};
    scanpp::sscanner scan6(str6);
    ASSERT_EQ(scan6.getFirst(), "");
}

TEST(sscanner, getFirstResetsPos) {
    std::string str1 = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Integer egestas.";
    scanpp::sscanner scan1(str1);
    ASSERT_EQ(scan1.getFirst(), "Lorem");
    ASSERT_EQ(scan1.getNext(), "ipsum");
    ASSERT_EQ(scan1.getNext(), "dolor");

    ASSERT_EQ(scan1.getFirst(), "Lorem");
    ASSERT_EQ(scan1.getNext(), "ipsum");
    ASSERT_EQ(scan1.getNext(), "dolor");
}

TEST(sscanner, getFirstHandlesWhiteSpaceFront) {
    std::string str1 = "     Lorem        ipsum       dolor sit amet, consectetur adipiscing elit. Integer egestas.";
    scanpp::sscanner scan1(str1);
    ASSERT_EQ(scan1.getFirst(), "Lorem");
}

TEST(sscanner, getFirstHandlesAllWhiteSpace) {
    std::string str(50, ' ');
    scanpp::sscanner sscanner(str);
    ASSERT_EQ(sscanner.getFirst(), "");
}