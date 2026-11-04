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
    std::string str = "123 not-a-number hi100 h00p 100p -100 0x15 015 0b100 9147483647";
    scanpp::sscanner scanner(str);

    ASSERT_TRUE(scanner.hasNextInt()); //123
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextInt()); //not-a-number
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextInt()); //hi100
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextInt()); //h00p
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextInt()); //100p
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextInt()); //-100
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextInt()); //0x15
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextInt()); //015
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextInt()); //0b100
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextInt()); //9147483647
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
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextUInt());
}

TEST(sscanner, hasNextLong) {
    std::string str = "123 hi -500 9147483647 0x50";

    scanpp::sscanner scanner(str);

    ASSERT_TRUE(scanner.hasNextLong());
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextLong());
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextLong());
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextLong());
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextLong());
}

// TEST(sscanner, hasNextULong) {
//     std::string str = "123 hi -500 9147483647 0x50";

//     scanpp::sscanner scanner(str);

//     ASSERT_TRUE(scanner.hasNextULong());
//     scanner.getNext();
//     ASSERT_FALSE(scanner.hasNextULong());
//     scanner.getNext();
//     ASSERT_FALSE(scanner.hasNextULong());
//     scanner.getNext();
//     ASSERT_TRUE(scanner.hasNextULong());
//     scanner.getNext();
//     ASSERT_TRUE(scanner.hasNextULong());
// }