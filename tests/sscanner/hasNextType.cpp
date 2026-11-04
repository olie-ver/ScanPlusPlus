#include <testpp/testpp.hpp>

#include "../../include/sscanner.hpp"

TEST(sscanner, hasNextChar) {
    std::string str = "hi there";
    scanpp::sscanner scanner(str);

    ASSERT_TRUE(scanner.hasNextChar());
    scanner.seekg(str.size());
    ASSERT_FALSE(scanner.hasNextChar());
} 

TEST(sscanner, hasNextUChar) {
    std::string str = "hi there";
    scanpp::sscanner scanner(str);

    ASSERT_TRUE(scanner.hasNextUChar());
    scanner.seekg(str.size());
    ASSERT_FALSE(scanner.hasNextUChar());
}

TEST(sscanner, hasNextInt) {
    std::string str = "123 hi -500";
    scanpp::sscanner scanner(str);

    ASSERT_TRUE(scanner.hasNextInt());
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextInt());
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextInt());
}

TEST(sscanner, hasNextUInt) {
    std::string str = "123 hi -500 9147483647"; //last number is too large for a uint (on my M1 Mac)
    scanpp::sscanner scanner(str);

    ASSERT_TRUE(scanner.hasNextInt());
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextUInt());
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextUInt());
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextUInt());
}

TEST(sscanner, hasNextLong) {

}