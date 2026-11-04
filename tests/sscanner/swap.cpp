#include <testpp/testpp.hpp>

#include "../../include/sscanner.hpp"

TEST(sscanner, swap) {
    std::string str1 = "Hi there my name is Jeff";
    std::string str2 = "No it's not, my name is Josh";

    scanpp::sscanner scanner(str1);
    ASSERT_EQ(scanner.getFirst(), "Hi");
    ASSERT_EQ(scanner.getNext(), "there");
    ASSERT_EQ(scanner.tellg(), 8);

    scanner.swap(str2);
    ASSERT_EQ(scanner.tellg(), 0);
    ASSERT_EQ(scanner.getFirst(), "No");
    ASSERT_EQ(scanner.getNext(), "it's");
}