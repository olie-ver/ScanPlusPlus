#include <testpp/testpp.hpp>

#include "../../include/sscanner.hpp"

TEST(sscanner, hasPrevChar) {
    std::string str = "hi there";
    scanpp::sscanner scanner(str);

    ASSERT_FALSE(scanner.hasPrevChar());
    scanner.seekg(str.size());
    ASSERT_TRUE(scanner.hasPrevChar());
} 

TEST(sscanner, hasPrevUChar) {
    std::string str = "hi there";
    scanpp::sscanner scanner(str);

    ASSERT_FALSE(scanner.hasPrevUChar());
    scanner.seekg(str.size());
    ASSERT_TRUE(scanner.hasPrevUChar());
}

TEST(sscanner, hasPrevInt) {
    std::string str = "123 hi -500";
    scanpp::sscanner scanner(str);

    ASSERT_FALSE(scanner.hasPrevInt()); //False because -500 is the last, not the previous
    scanner.getLast();
    ASSERT_FALSE(scanner.hasPrevInt());
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevInt());

    std::string str2 = "hi123 123bye 123 hi -500 .";
    scanpp::sscanner scanner2(str2);

    scanner2.getLast();
    EXPECT_TRUE(scanner2.hasPrevInt()); //True because -500 is the second to last
    scanner2.getPrev();
    ASSERT_FALSE(scanner2.hasPrevInt());
    scanner2.getPrev();
    ASSERT_TRUE(scanner2.hasPrevInt());
    scanner2.getPrev();
    ASSERT_FALSE(scanner2.hasPrevInt());
    scanner2.getPrev();
    ASSERT_FALSE(scanner2.hasPrevInt());
}

TEST(sscanner, hasPrevUInt) {
    std::string str = "123 hi -500 9147483647 . "; //last number is too large for a uint (on my M1 Mac)
    scanpp::sscanner scanner(str);

    scanner.getLast();
    ASSERT_FALSE(scanner.hasPrevUInt());
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevUInt());
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevUInt());
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevUInt());
}

TEST(sscanner, hasPrevLong) {
    std::string str = "123 hi -500 9147483647 0x50 .";

    scanpp::sscanner scanner(str);
    scanner.getLast();
    ASSERT_TRUE(scanner.hasPrevLong());
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevLong());
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevLong());
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevLong());
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevLong());
}

// TEST(sscanner, hasPrevULong) {
//     std::string str = "123 hi -500 9147483647 0x50 .";

//     scanpp::sscanner scanner(str);
//     scanner.getLast();
//     ASSERT_TRUE(scanner.hasPrevULong());
//     scanner.getPrev();
//     ASSERT_TRUE(scanner.hasPrevULong());
//     scanner.getPrev();
//     ASSERT_FALSE(scanner.hasPrevULong());
//     scanner.getPrev();
//     ASSERT_FALSE(scanner.hasPrevULong());
//     scanner.getPrev();
//     ASSERT_TRUE(scanner.hasPrevULong());
// }