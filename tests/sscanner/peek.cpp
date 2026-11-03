#include <testpp/testpp.hpp>

#include "../../include/sscanner.hpp"

TEST(sscanner, peekFirst) {
    std::string str = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Integer egestas.";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(scanner.peekFirst(), "Lorem");
    ASSERT_EQ(scanner.getFirst(), "Lorem");
    ASSERT_EQ(scanner.peekFirst(), scanner.getFirst());
}

TEST(sscanner, peekLast) {
    std::string str = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Integer egestas.";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(scanner.peekLast(), "egestas.");
    ASSERT_EQ(scanner.getLast(), "egestas.");
    ASSERT_EQ(scanner.peekLast(), scanner.getLast());
}

TEST(sscanner, peekNext) {
    std::string str = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Integer egestas.";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(scanner.peekNext(), "Lorem");
    ASSERT_EQ(scanner.getNext(), "Lorem");
    ASSERT_EQ(scanner.peekNext(), scanner.getNext());

    std::string str2;
    while (str2 != "egestas.") {
        str2 = scanner.getNext();
    }
    ASSERT_EQ(scanner.peekNext(), "");
}

TEST(sscanner, peekPrev) {
    std::string str = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Integer egestas.";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(scanner.peekPrev(), "");
    ASSERT_EQ(scanner.getLast(), "egestas.");
    ASSERT_EQ(scanner.peekPrev(), "Integer");

    std::string str2;
    while (str2 != "Lorem") {
        str2 = scanner.getPrev();
    }
    ASSERT_EQ(scanner.peekPrev(), "");
}

TEST(sscanner, mixPeekPrev_Next) {
    std::string str = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Integer egestas.";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(scanner.peekPrev(), "");
    ASSERT_EQ(scanner.getLast(), "egestas.");
    ASSERT_EQ(scanner.peekPrev(), "Integer");

    std::string str2;
    while (str2 != "Lorem") {
        str2 = scanner.getPrev();
    }
    ASSERT_EQ(scanner.peekPrev(), "");
}