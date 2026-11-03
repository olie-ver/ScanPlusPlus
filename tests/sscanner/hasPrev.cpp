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