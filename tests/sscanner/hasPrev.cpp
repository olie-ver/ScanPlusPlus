#include <testpp/testpp.hpp>

#include "../../include/sscanner.hpp"

TEST(sscanner, hasPrev) {
    std::string str = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Integer egestas.";
    scanpp::sscanner scanner(str);

    ASSERT_FALSE(scanner.hasPrev());
    ASSERT_EQ(scanner.getLast(), "egestas.");

    ASSERT_TRUE(scanner.hasPrev());
    ASSERT_EQ(scanner.getPrev(), "Integer");
    ASSERT_EQ(scanner.getPrev(), "elit.");
}

TEST(sscanner, mixHasPrev_Get) {
    std::string str = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Integer egestas.";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(scanner.getLast(), "egestas.");
    ASSERT_TRUE(scanner.hasPrev());
    ASSERT_EQ(scanner.getPrev(), "Integer");
    ASSERT_EQ(scanner.getNext(), "egestas.");
    ASSERT_TRUE(scanner.hasPrev());
    ASSERT_EQ(scanner.getPrev(), "Integer");
}

TEST(sscanner, hasPrevReturnsFalse) {
    std::string str = "Lorem ipsum";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(scanner.getLast(), "ipsum");
    ASSERT_TRUE(scanner.hasPrev());
    ASSERT_EQ(scanner.getPrev(), "Lorem");
    ASSERT_FALSE(scanner.hasPrev());
    ASSERT_EQ(scanner.getPrev(), "");
}

TEST(sscanner, mixHasPrev_HasNext) {
    std::string str = "Lorem ipsum dolor";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(scanner.getLast(), "dolor");
    ASSERT_TRUE(scanner.hasPrev());
    ASSERT_EQ(scanner.getNext(), "");
    ASSERT_EQ(scanner.getPrev(), "dolor");

    scanpp::sscanner scanner2(str);
    ASSERT_EQ(scanner2.getNext(), "Lorem");
    ASSERT_EQ(scanner2.getNext(), "ipsum");
    ASSERT_TRUE(scanner2.hasNext());
    ASSERT_EQ(scanner2.getPrev(), "Lorem");
    ASSERT_EQ(scanner2.getNext(), "ipsum");
}

TEST(sscanner, multipleHasPrevWorks) {
    std::string str = "Lorem ipsum";
    scanpp::sscanner scanner(str);

    scanner.getLast();
    ASSERT_TRUE(scanner.hasPrev());
    ASSERT_EQ(scanner.peekPrev(), "Lorem");
    ASSERT_TRUE(scanner.hasPrev());
    ASSERT_EQ(scanner.peekPrev(), "Lorem");
    ASSERT_TRUE(scanner.hasPrev());
    ASSERT_EQ(scanner.peekPrev(), "Lorem");
}