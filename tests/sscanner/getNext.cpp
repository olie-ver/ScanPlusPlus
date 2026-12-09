#include <testpp/testpp.hpp>

#include <iostream>
#include "../../include/sscanner.hpp"
#include "../split.hpp"

TEST(sscanner, getNext) {
    std::string str1 = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Integer egestas.";
    scanpp::sscanner scan1(str1);
    ASSERT_EQ(scan1.getNext(), "Lorem");
    ASSERT_EQ(scan1.tellg(), 5);
    ASSERT_EQ(scan1.getNext(), "ipsum");
    ASSERT_EQ(scan1.getNext(), "dolor");
    ASSERT_EQ(scan1.getNext(), "sit");
    ASSERT_EQ(scan1.getNext(), "amet,");
    ASSERT_EQ(scan1.getNext(), "consectetur");
    ASSERT_EQ(scan1.getNext(), "adipiscing");
    ASSERT_EQ(scan1.getNext(), "elit.");
    ASSERT_EQ(scan1.getNext(), "Integer");
    ASSERT_EQ(scan1.getNext(), "egestas.");
    ASSERT_EQ(scan1.getNext(), "");

    std::string_view str2 = "Nam feugiat, nisi ut cursus.";
    scanpp::sscanner scan2(str2);
    ASSERT_EQ(scan2.getNext(), "Nam");
    ASSERT_EQ(scan2.getNext(), "feugiat,");
    ASSERT_EQ(scan2.getNext(), "nisi");
    ASSERT_EQ(scan2.getNext(), "ut");
    ASSERT_EQ(scan2.getNext(), "cursus.");
    ASSERT_EQ(scan2.getNext(), "");

    const char* str3 = "Quisque at sagittis massa, sit amet finibus.";
    scanpp::sscanner scan3(str3);
    ASSERT_EQ(scan3.getNext(), "Quisque");
    ASSERT_EQ(scan3.getNext(), "at");
    ASSERT_EQ(scan3.getNext(), "sagittis");
    ASSERT_EQ(scan3.getNext(), "massa,");
    ASSERT_EQ(scan3.getNext(), "sit");
    ASSERT_EQ(scan3.getNext(), "amet");
    ASSERT_EQ(scan3.getNext(), "finibus.");
    ASSERT_EQ(scan3.getNext(), "");

    std::array<char, 10> str4 = {'L', 'o', 'r', 'e', 'm', ' ', 'l', 'e', 'o', '.'};
    scanpp::sscanner scan4(str4);
    ASSERT_EQ(scan4.getNext(), "Lorem");
    ASSERT_EQ(scan4.getNext(), "leo.");
    ASSERT_EQ(scan4.getNext(), "");

    char str5[] = {'L', 'o', 'r', 'e', 'm', ' ', 'l', 'e', 'o', '.', '\0'};
    scanpp::sscanner scan5(str5);
    ASSERT_EQ(scan5.getNext(), "Lorem");
    ASSERT_EQ(scan5.getNext(), "leo.");
    ASSERT_EQ(scan5.getNext(), "");

    char str6[] = {'\0', 'L', 'o', 'r', 'e', 'm', ' ', 'l', 'e', 'o', '.', '\0'};
    scanpp::sscanner scan6(str6);
    ASSERT_EQ(scan6.getNext(), "");
    ASSERT_EQ(scan6.getNext(), "");
    ASSERT_EQ(scan6.getNext(), "");
}

TEST(sscanner, getNextHandlesWhiteSpaceFront) {
    std::string str1 = "     Lorem        ipsum       dolor sit amet, consectetur adipiscing elit. Integer egestas.";
    scanpp::sscanner scan1(str1);
    ASSERT_EQ(scan1.getNext(), "Lorem");
    ASSERT_EQ(scan1.getNext(), "ipsum");
    ASSERT_EQ(scan1.getNext(), "dolor");
}

TEST(sscanner, getNextHandlesAllWhiteSpace) {
    std::string str(50, ' ');
    scanpp::sscanner sscanner(str);
    ASSERT_EQ(sscanner.getNext(), "");
    ASSERT_EQ(sscanner.getNext(), "");
}

TEST(sscanner, readPastEndReturnsEmpty) {
    std::string str1 = "     Lorem        ipsum       dolor sit amet, consectetur adipiscing elit. Integer egestas.";
    scanpp::sscanner scan1(str1);
    ASSERT_EQ(scan1.getLast(), "egestas.");
    ASSERT_EQ(scan1.getNext(), "");
    ASSERT_EQ(scan1.getNext(), "");
}

TEST(sscanner, getNextMiddleWhiteSpace) {
    std::string str = "Lorem                              ipsum";
    scanpp::sscanner scan(str);

    scan.seekg(10, std::ios::beg);
    ASSERT_EQ(scan.getNext(), "ipsum");
}

TEST(sscanner, getNextHandlesCharTokens) {
    std::string str = " a b c d e f g h i j k l m n o p q r s t u v w x y z ";
    scanpp::sscanner scanner(str);

    std::vector<std::string> tokens = split(str);
    for (const auto& l : tokens) {
        ASSERT_EQ(scanner.getNext(), l);
    }
}