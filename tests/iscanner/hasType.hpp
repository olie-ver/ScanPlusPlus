#include <testpp/testpp.hpp>

#include "../../include/iscanner.hpp"
#include "global.hpp"
























TEST(iscanner, hasChar) {
    scanner.clear();
    ASSERT_FALSE(scanner.hasFirstChar());
    ASSERT_FALSE(scanner.hasNextChar());
    ASSERT_FALSE(scanner.hasPrevChar());
    ASSERT_FALSE(scanner.hasLastChar());

    ASSERT_EQ(scanner.getNext(), "Woohoo");
    scanner.seekg(0, std::ios::beg);

    ASSERT_TRUE(scanner.hasFirstChar());
    ASSERT_TRUE(scanner.hasNextChar());
    ASSERT_TRUE(scanner.hasLastChar());

    scanner.seekg(2, std::ios::beg);
    ASSERT_TRUE(scanner.hasPrevChar());

    scanner.clear();
    ASSERT_EQ(scanner.getNext(), "a");
    scanner.seekg(0, std::ios::beg);
    ASSERT_TRUE(scanner.hasFirstChar());
    ASSERT_TRUE(scanner.hasNextChar());
    ASSERT_TRUE(scanner.hasLastChar());
    ASSERT_FALSE(scanner.hasPrevChar());

    scanner.seekg(0, std::ios::end);
    ASSERT_TRUE(scanner.hasPrevChar());
}
