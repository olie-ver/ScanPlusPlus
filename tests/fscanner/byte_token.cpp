#include <testpp/testpp.hpp>
#include <iostream>
#include "../split.hpp"

#include "../../include/scanpp/fscanner.hpp"

TEST(fscanner, peekNextByte_Token) {
    scanpp::fscanner scanner("tests/fscanner/files/500loremipsum.txt");
    ASSERT_EQ(scanner.getNext(), "Lorem");
    ASSERT_EQ(scanner.getNext(), "ipsum");
    ASSERT_EQ(scanner.peekNextByte(), std::byte{' '});
    ASSERT_EQ(scanner.peekPrevByte(), std::byte{' '});
}

TEST(fscanner, peekPrevByte_Token) {
    scanpp::fscanner scanner("tests/fscanner/files/500loremipsum.txt");
    scanner.seekg(0, std::ios::end);
    ASSERT_EQ(scanner.getPrev(), "dui.");
    ASSERT_EQ(scanner.getPrev(), "dui");
    ASSERT_EQ(scanner.peekNextByte(), std::byte{' '});
    ASSERT_EQ(scanner.peekPrevByte(), std::byte{' '});
}