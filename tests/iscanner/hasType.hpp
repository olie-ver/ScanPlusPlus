#include <testpp/testpp.hpp>
#include <iostream>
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

TEST(iscanner, hasBool) {
    scanner.clear();

    ASSERT_EQ(scanner.peekNext(), "true");
    ASSERT_TRUE(scanner.nextIs<bool>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "T");
    ASSERT_TRUE(scanner.nextIs<bool>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "F");
    ASSERT_TRUE(scanner.nextIs<bool>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "falSE");
    ASSERT_TRUE(scanner.nextIs<bool>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "1");
    ASSERT_TRUE(scanner.nextIs<bool>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "0");
    ASSERT_TRUE(scanner.nextIs<bool>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "1235");
    ASSERT_TRUE(scanner.nextIs<bool>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "-135");
    ASSERT_TRUE(scanner.nextIs<bool>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "notABool");
    ASSERT_FALSE(scanner.nextIs<bool>());
    ASSERT_EQ(scanner.getNext(), "notABool");
    ASSERT_EQ(scanner.getNext(), "BUFFER");

    ASSERT_EQ(scanner.peekPrev(), "notABool");
    ASSERT_FALSE(scanner.prevIs<bool>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "-135");
    ASSERT_TRUE(scanner.prevIs<bool>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "1235");
    ASSERT_TRUE(scanner.prevIs<bool>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "0");
    ASSERT_TRUE(scanner.prevIs<bool>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "1");
    ASSERT_TRUE(scanner.prevIs<bool>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "falSE");
    ASSERT_TRUE(scanner.prevIs<bool>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "F");
    ASSERT_TRUE(scanner.prevIs<bool>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "T");
    ASSERT_TRUE(scanner.prevIs<bool>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "true");
    ASSERT_TRUE(scanner.prevIs<bool>());
    scanner.getPrev();
}

TEST(iscanner, hasShort) {
    scanner.clear();
    ASSERT_EQ(scanner.peekNext(), "shawty");
    ASSERT_FALSE(scanner.nextIs<short>());
    scanner.getNext();

    ASSERT_EQ(scanner.peekNext(), "-32768");
    ASSERT_TRUE(scanner.nextIs<short>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "32767");
    ASSERT_TRUE(scanner.nextIs<short>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "0");
    ASSERT_TRUE(scanner.nextIs<short>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "-99999");
    ASSERT_FALSE(scanner.nextIs<short>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "99999");
    ASSERT_FALSE(scanner.nextIs<short>());
    scanner.getNext();
    ASSERT_EQ(scanner.getNext(), "BUFFER");

    ASSERT_EQ(scanner.peekPrev(), "99999");
    ASSERT_FALSE(scanner.prevIs<short>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "-99999");
    ASSERT_FALSE(scanner.prevIs<short>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "0");
    ASSERT_TRUE(scanner.prevIs<short>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "32767");
    ASSERT_TRUE(scanner.prevIs<short>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "-32768");
    ASSERT_TRUE(scanner.prevIs<short>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "shawty");
    ASSERT_FALSE(scanner.prevIs<short>());
    scanner.getPrev();
}

TEST(iscanner, hasUShort) {
    scanner.clear();
    ASSERT_EQ(scanner.peekNext(), "ushorty");
    ASSERT_FALSE(scanner.nextIs<unsigned short>());
    scanner.getNext();

    ASSERT_EQ(scanner.peekNext(), "-32768");
    ASSERT_FALSE(scanner.nextIs<unsigned short>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "65535");
    ASSERT_TRUE(scanner.nextIs<unsigned short>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "0");
    ASSERT_TRUE(scanner.nextIs<unsigned short>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "-99999");
    ASSERT_FALSE(scanner.nextIs<unsigned short>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "99999");
    ASSERT_FALSE(scanner.nextIs<unsigned short>());
    scanner.getNext();
    ASSERT_EQ(scanner.getNext(), "BUFFER");

    ASSERT_EQ(scanner.peekPrev(), "99999");
    ASSERT_FALSE(scanner.prevIs<unsigned short>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "-99999");
    ASSERT_FALSE(scanner.prevIs<unsigned short>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "0");
    ASSERT_TRUE(scanner.prevIs<unsigned short>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "65535");
    ASSERT_TRUE(scanner.prevIs<unsigned short>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "-32768");
    ASSERT_FALSE(scanner.prevIs<unsigned short>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "ushorty");
    ASSERT_FALSE(scanner.prevIs<unsigned short>());
    scanner.getPrev();
}

TEST(iscanner, hasInt) {
    scanner.clear();
    ASSERT_EQ(scanner.peekNext(), "inty");
    ASSERT_FALSE(scanner.nextIs<int>());
    scanner.getNext();

    ASSERT_EQ(scanner.peekNext(), "-2147483648");
    ASSERT_TRUE(scanner.nextIs<int>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "2147483647");
    ASSERT_TRUE(scanner.nextIs<int>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "-9999999999");
    ASSERT_FALSE(scanner.nextIs<int>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "9999999999");
    ASSERT_FALSE(scanner.nextIs<int>());
    scanner.getNext();
    ASSERT_EQ(scanner.getNext(), "BUFFER");

    ASSERT_EQ(scanner.peekPrev(), "9999999999");
    ASSERT_FALSE(scanner.prevIs<int>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "-9999999999");
    ASSERT_FALSE(scanner.prevIs<int>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "2147483647");
    ASSERT_TRUE(scanner.prevIs<int>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "-2147483648");
    ASSERT_TRUE(scanner.prevIs<int>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "inty");
    ASSERT_FALSE(scanner.prevIs<int>());
    scanner.getPrev();
}

TEST(iscanner, hasUInt) {
    scanner.clear();
    ASSERT_EQ(scanner.peekNext(), "uinty");
    ASSERT_FALSE(scanner.nextIs<unsigned int>());
    scanner.getNext();

    ASSERT_EQ(scanner.peekNext(), "-2147483648");
    ASSERT_FALSE(scanner.nextIs<unsigned int>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "4294967295");
    ASSERT_TRUE(scanner.nextIs<unsigned int>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "-9999999999");
    ASSERT_FALSE(scanner.nextIs<unsigned int>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "9999999999");
    ASSERT_FALSE(scanner.nextIs<unsigned int>());
    scanner.getNext();
    ASSERT_EQ(scanner.getNext(), "BUFFER");

    ASSERT_EQ(scanner.peekPrev(), "9999999999");
    ASSERT_FALSE(scanner.prevIs<unsigned int>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "-9999999999");
    ASSERT_FALSE(scanner.prevIs<unsigned int>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "4294967295");
    ASSERT_TRUE(scanner.prevIs<unsigned int>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "-2147483648");
    ASSERT_FALSE(scanner.prevIs<unsigned int>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "uinty");
    ASSERT_FALSE(scanner.prevIs<unsigned int>());
    scanner.getPrev();
}

//Because on my machine long and long long are the same number of bits, I will not be retesting for long long and unsigned long long
TEST(iscanner, hasLong) {
    scanner.clear();
    ASSERT_EQ(scanner.peekNext(), "longy");
    ASSERT_FALSE(scanner.nextIs<long>());
    scanner.getNext();

    ASSERT_EQ(scanner.peekNext(), "-9223372036854775808");
    ASSERT_TRUE(scanner.nextIs<long>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "9223372036854775807");
    ASSERT_TRUE(scanner.nextIs<long>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "-9999999999999999999");
    ASSERT_FALSE(scanner.nextIs<long>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "9999999999999999999");
    ASSERT_FALSE(scanner.nextIs<long>());
    scanner.getNext();
    ASSERT_EQ(scanner.getNext(), "BUFFER");

    ASSERT_EQ(scanner.peekPrev(), "9999999999999999999");
    ASSERT_FALSE(scanner.prevIs<long>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "-9999999999999999999");
    ASSERT_FALSE(scanner.prevIs<long>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "9223372036854775807");
    ASSERT_TRUE(scanner.prevIs<long>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "-9223372036854775808");
    ASSERT_TRUE(scanner.prevIs<long>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "longy");
    ASSERT_FALSE(scanner.prevIs<long>());
    scanner.getPrev();
}

TEST(iscanner, hasULong) {
    scanner.clear();
    ASSERT_EQ(scanner.peekNext(), "ulongy");
    ASSERT_FALSE(scanner.nextIs<unsigned long>());
    scanner.getNext();

    ASSERT_EQ(scanner.peekNext(), "-9223372036854775808");
    ASSERT_FALSE(scanner.nextIs<unsigned long>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "18446744073709551615");
    ASSERT_TRUE(scanner.nextIs<unsigned long>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "-9999999999999999999");
    ASSERT_FALSE(scanner.nextIs<unsigned long>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "99999999999999999999");
    ASSERT_FALSE(scanner.nextIs<unsigned long>());
    scanner.getNext();
    ASSERT_EQ(scanner.getNext(), "BUFFER");

    ASSERT_EQ(scanner.peekPrev(), "99999999999999999999");
    ASSERT_FALSE(scanner.prevIs<unsigned long>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "-9999999999999999999");
    ASSERT_FALSE(scanner.prevIs<unsigned long>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "18446744073709551615");
    ASSERT_TRUE(scanner.prevIs<unsigned long>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "-9223372036854775808");
    ASSERT_FALSE(scanner.prevIs<unsigned long>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "ulongy");
    ASSERT_FALSE(scanner.prevIs<unsigned long>());
    scanner.getPrev();
}

TEST(iscanner, hasFloat) {
    scanner.clear();
    ASSERT_EQ(scanner.peekNext(), "floaty");
    ASSERT_FALSE(scanner.nextIs<float>());
    scanner.getNext();

    ASSERT_EQ(scanner.peekNext(), "235.295");
    ASSERT_TRUE(scanner.nextIs<float>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "4033.084");
    ASSERT_TRUE(scanner.nextIs<float>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "34.93469");
    ASSERT_TRUE(scanner.nextIs<float>());
    scanner.getNext();
    ASSERT_EQ(scanner.getNext(), "BUFFER");

    ASSERT_EQ(scanner.peekPrev(), "34.93469");
    ASSERT_TRUE(scanner.prevIs<float>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "4033.084");
    ASSERT_TRUE(scanner.prevIs<float>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "235.295");
    ASSERT_TRUE(scanner.prevIs<float>());
    scanner.getPrev();
}

TEST(iscanner, hasDouble) {
    scanner.clear();
    ASSERT_EQ(scanner.peekNext(), "doubly");
    ASSERT_FALSE(scanner.nextIs<double>());
    scanner.getNext();

    ASSERT_EQ(scanner.peekNext(), "9.2287681742749");
    ASSERT_TRUE(scanner.nextIs<double>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "484705.88404289");
    ASSERT_TRUE(scanner.nextIs<double>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "3474.1193464539");
    ASSERT_TRUE(scanner.nextIs<double>());
    scanner.getNext();
    ASSERT_EQ(scanner.getNext(), "BUFFER");

    ASSERT_EQ(scanner.peekPrev(), "3474.1193464539");
    ASSERT_TRUE(scanner.prevIs<double>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "484705.88404289");
    ASSERT_TRUE(scanner.prevIs<double>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "9.2287681742749");
    ASSERT_TRUE(scanner.prevIs<double>());
    scanner.getPrev();
}

TEST(iscanner, hasLongDouble) {
    scanner.clear();
    ASSERT_EQ(scanner.peekNext(), "longdoubly");
    ASSERT_FALSE(scanner.nextIs<long double>());
    scanner.getNext();

    ASSERT_EQ(scanner.peekNext(), "9.2287681742749");
    ASSERT_TRUE(scanner.nextIs<long double>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "484705.88404289");
    ASSERT_TRUE(scanner.nextIs<long double>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "3474.1193464539");
    ASSERT_TRUE(scanner.nextIs<long double>());
    scanner.getNext();
    ASSERT_EQ(scanner.getNext(), "BUFFER");

    ASSERT_EQ(scanner.peekPrev(), "3474.1193464539");
    ASSERT_TRUE(scanner.prevIs<long double>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "484705.88404289");
    ASSERT_TRUE(scanner.prevIs<long double>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "9.2287681742749");
    ASSERT_TRUE(scanner.prevIs<long double>());
    scanner.getPrev();
}