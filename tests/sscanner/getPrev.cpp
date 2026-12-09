#include <testpp/testpp.hpp>

#include "../../include/sscanner.hpp"
#include "../split.hpp"

TEST(sscanner, getPrev) {
    std::string str1 = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Integer egestas.";
    scanpp::sscanner scan1(str1);
    ASSERT_EQ(scan1.getLast(), "egestas.");
    ASSERT_EQ(scan1.getPrev(), "Integer");
    ASSERT_EQ(scan1.getPrev(), "elit.");
    ASSERT_EQ(scan1.getPrev(), "adipiscing");
    ASSERT_EQ(scan1.getPrev(), "consectetur");
    ASSERT_EQ(scan1.getPrev(), "amet,");
    ASSERT_EQ(scan1.getPrev(), "sit");
    ASSERT_EQ(scan1.getPrev(), "dolor");
    ASSERT_EQ(scan1.getPrev(), "ipsum");
    ASSERT_EQ(scan1.getPrev(), "Lorem");
    ASSERT_EQ(scan1.getPrev(), "");

    std::string_view str2 = "Nam feugiat, nisi ut cursus.";
    scanpp::sscanner scan2(str2);
    ASSERT_EQ(scan2.getLast(), "cursus.");
    ASSERT_EQ(scan2.getPrev(), "ut");
    ASSERT_EQ(scan2.getPrev(), "nisi");
    ASSERT_EQ(scan2.getPrev(), "feugiat,");
    ASSERT_EQ(scan2.getPrev(), "Nam");
    ASSERT_EQ(scan2.getPrev(), "");

    const char* str3 = "Quisque at sagittis massa, sit amet finibus.";
    scanpp::sscanner scan3(str3);
    ASSERT_EQ(scan3.getLast(), "finibus.");
    ASSERT_EQ(scan3.getPrev(), "amet");
    ASSERT_EQ(scan3.getPrev(), "sit");
    ASSERT_EQ(scan3.getPrev(), "massa,");
    ASSERT_EQ(scan3.getPrev(), "sagittis");
    ASSERT_EQ(scan3.getPrev(), "at");
    ASSERT_EQ(scan3.getPrev(), "Quisque");
    ASSERT_EQ(scan3.getPrev(), "");

    std::array<char, 10> str4 = {'L', 'o', 'r', 'e', 'm', ' ', 'l', 'e', 'o', '.'};
    scanpp::sscanner scan4(str4);
    ASSERT_EQ(scan4.getLast(), "leo.");
    ASSERT_EQ(scan4.getPrev(), "Lorem");
    ASSERT_EQ(scan4.getPrev(), "");

    char str5[] = {'L', 'o', 'r', 'e', 'm', ' ', 'l', 'e', 'o', '.', '\0'};
    scanpp::sscanner scan5(str5);
    ASSERT_EQ(scan5.getLast(), "leo.");
    ASSERT_EQ(scan5.getPrev(), "Lorem");
    ASSERT_EQ(scan5.getPrev(), "");

    char str6[] = {'\0', 'L', 'o', 'r', 'e', 'm', ' ', 'l', 'e', 'o', '.', '\0'};
    scanpp::sscanner scan6(str6);
    ASSERT_EQ(scan6.getLast(), "");
    ASSERT_EQ(scan6.getPrev(), "");
    ASSERT_EQ(scan6.getPrev(), "");
}

TEST(sscanner, getPrevHandlesWhiteSpaceBack) {
    std::string str1 = "          Lorem          ipsum         dolor        sit      amet,     consectetur    adipiscing   elit.  Integer egestas.";
    scanpp::sscanner scan1(str1);
    ASSERT_EQ(scan1.getLast(), "egestas.");
    ASSERT_EQ(scan1.getPrev(), "Integer");
    ASSERT_EQ(scan1.getPrev(), "elit.");
    ASSERT_EQ(scan1.getPrev(), "adipiscing");
    ASSERT_EQ(scan1.getPrev(), "consectetur");
    ASSERT_EQ(scan1.getPrev(), "amet,");
    ASSERT_EQ(scan1.getPrev(), "sit");
    ASSERT_EQ(scan1.getPrev(), "dolor");
    ASSERT_EQ(scan1.getPrev(), "ipsum");
    ASSERT_EQ(scan1.getPrev(), "Lorem");
    ASSERT_EQ(scan1.getPrev(), "");
}

TEST(sscanner, getPrevHandlesAllWhiteSpace) {
    std::string str(50, ' ');
    scanpp::sscanner sscanner(str);
    ASSERT_EQ(sscanner.getLast(), "");
    ASSERT_EQ(sscanner.getPrev(), "");
}

TEST(sscanner, getPrevMiddleWhiteSpace) {
    std::string str = "Lorem                              ipsum";
    scanpp::sscanner scan(str);

    scan.seekg(28, std::ios::beg);
    ASSERT_EQ(scan.getPrev(), "Lorem");
}

TEST(sscanner, getPrevHandlesCharTokens) {
    std::string str = " a b c d e f g h i j k l m n o p q r s t u v w x y z ";
    scanpp::sscanner scanner(str);

    std::vector<std::string> tokens = split(str);
    std::reverse(tokens.begin(), tokens.end());
    scanner.seekg(0, std::ios::end);

    for (const auto& l : tokens) {
        ASSERT_EQ(scanner.getPrev(), l);
    }
}