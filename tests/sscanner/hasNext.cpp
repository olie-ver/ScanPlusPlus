#include <testpp/testpp.hpp>

#include "../../include/sscanner.hpp"

TEST(sscanner, hasNext) {
    std::string str = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Integer egestas.";
    scanpp::sscanner scanner(str);

    ASSERT_TRUE(scanner.hasNext());
    ASSERT_EQ(scanner.getNext(), "Lorem");
    ASSERT_EQ(scanner.getNext(), "ipsum");
}

TEST(sscanner, mixHasNext_Get) {
    std::string str = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Integer egestas.";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(scanner.getFirst(), "Lorem");
    ASSERT_TRUE(scanner.hasNext());
    ASSERT_EQ(scanner.getNext(), "ipsum");
    ASSERT_EQ(scanner.getPrev(), "Lorem");
    ASSERT_TRUE(scanner.hasNext());
    ASSERT_EQ(scanner.getNext(), "ipsum");
}

TEST(sscanner, hasNextReturnsFalse) {
    std::string str = "Lorem ipsum";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(scanner.getFirst(), "Lorem");
    ASSERT_TRUE(scanner.hasNext());
    ASSERT_EQ(scanner.getNext(), "ipsum");
    ASSERT_FALSE(scanner.hasNext());
    ASSERT_EQ(scanner.getNext(), "");
}

TEST(sscanner, multipleHasNextWorks) {
    std::string str = "Lorem ipsum";
    scanpp::sscanner scanner(str);

    ASSERT_TRUE(scanner.hasNext());
    ASSERT_EQ(scanner.peekNext(), "Lorem");
    ASSERT_TRUE(scanner.hasNext());
    ASSERT_EQ(scanner.peekNext(), "Lorem");
    ASSERT_TRUE(scanner.hasNext());
    ASSERT_EQ(scanner.peekNext(), "Lorem");
}