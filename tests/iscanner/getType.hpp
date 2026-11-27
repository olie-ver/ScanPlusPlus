#pragma once
#include <testpp/testpp.hpp>
#include "../../include/iscanner.hpp"
#include "global.hpp"


























TEST(iscanner, getChar) {
    scanner.clear();
    ASSERT_FALSE(scanner.hasFirstChar());
    ASSERT_FALSE(scanner.hasNextChar());
    ASSERT_FALSE(scanner.hasPrevChar());
    ASSERT_FALSE(scanner.hasLastChar());

    ASSERT_EQ(scanner.getNext(), "Woohoo");
    scanner.seekg(0, std::ios::beg);

    ASSERT_EQ(scanner.getFirstChar(), 'W');
    ASSERT_EQ(scanner.getNextChar(), 'o');
    ASSERT_EQ(scanner.getPrevChar(), 'W');
    ASSERT_EQ(scanner.getLastChar(), 'o');

    scanner.clear();
    ASSERT_EQ(scanner.getNext(), "a");
    scanner.seekg(0, std::ios::beg);
    ASSERT_EQ(scanner.getFirstChar(), 'a');
    ASSERT_EQ(scanner.getLastChar(), 'a');
    ASSERT_EQ(scanner.getPrevChar(), std::nullopt);
}

TEST(iscanner, getBool) {
    scanner.clear();

    ASSERT_EQ(scanner.peekNext(), "true");
    ASSERT_TRUE(scanner.nextIs<bool>());
    ASSERT_TRUE(*scanner.getNextAs<bool>());

    ASSERT_EQ(scanner.peekNext(), "T");
    ASSERT_TRUE(scanner.nextIs<bool>());
    ASSERT_TRUE(*scanner.getNextAs<bool>());

    ASSERT_EQ(scanner.peekNext(), "F");
    ASSERT_TRUE(scanner.nextIs<bool>());
    ASSERT_FALSE(*scanner.getNextAs<bool>());

    ASSERT_EQ(scanner.peekNext(), "falSE");
    ASSERT_TRUE(scanner.nextIs<bool>());
    ASSERT_FALSE(*scanner.getNextAs<bool>());

    ASSERT_EQ(scanner.peekNext(), "1");
    ASSERT_TRUE(scanner.nextIs<bool>());
    ASSERT_TRUE(*scanner.getNextAs<bool>());

    ASSERT_EQ(scanner.peekNext(), "0");
    ASSERT_TRUE(scanner.nextIs<bool>());
    ASSERT_FALSE(*scanner.getNextAs<bool>());

    ASSERT_EQ(scanner.peekNext(), "1235");
    ASSERT_TRUE(scanner.nextIs<bool>());
    ASSERT_TRUE(*scanner.getNextAs<bool>());

    ASSERT_EQ(scanner.peekNext(), "-135");
    ASSERT_TRUE(scanner.nextIs<bool>());
    ASSERT_TRUE(*scanner.getNextAs<bool>());

    ASSERT_EQ(scanner.peekNext(), "notABool");
    ASSERT_FALSE(scanner.nextIs<bool>());
    ASSERT_EQ(scanner.getNextAs<bool>(), std::nullopt);

    ASSERT_EQ(scanner.peekNext(), "BUFFER");
    ASSERT_EQ(scanner.getNextAs<bool>(), std::nullopt);

    ASSERT_EQ(scanner.peekPrev(), "notABool");
    ASSERT_FALSE(scanner.prevIs<bool>());
    ASSERT_EQ(scanner.getPrevAs<bool>(), std::nullopt);

    ASSERT_EQ(scanner.peekPrev(), "-135");
    ASSERT_TRUE(scanner.prevIs<bool>());
    ASSERT_TRUE(*scanner.getPrevAs<bool>());

    ASSERT_EQ(scanner.peekPrev(), "1235");
    ASSERT_TRUE(scanner.prevIs<bool>());
    ASSERT_TRUE(*scanner.getPrevAs<bool>());

    ASSERT_EQ(scanner.peekPrev(), "0");
    ASSERT_TRUE(scanner.prevIs<bool>());
    ASSERT_FALSE(*scanner.getPrevAs<bool>());

    ASSERT_EQ(scanner.peekPrev(), "1");
    ASSERT_TRUE(scanner.prevIs<bool>());
    ASSERT_TRUE(*scanner.getPrevAs<bool>());

    ASSERT_EQ(scanner.peekPrev(), "falSE");
    ASSERT_TRUE(scanner.prevIs<bool>());
    ASSERT_FALSE(*scanner.getPrevAs<bool>());

    ASSERT_EQ(scanner.peekPrev(), "F");
    ASSERT_TRUE(scanner.prevIs<bool>());
    ASSERT_FALSE(*scanner.getPrevAs<bool>());

    ASSERT_EQ(scanner.peekPrev(), "T");
    ASSERT_TRUE(scanner.prevIs<bool>());
    ASSERT_TRUE(*scanner.getPrevAs<bool>());

    ASSERT_EQ(scanner.peekPrev(), "true");
    ASSERT_TRUE(scanner.prevIs<bool>());
    ASSERT_TRUE(*scanner.getPrevAs<bool>());
}

TEST(iscanner, getShort) {
    scanner.clear();
    ASSERT_EQ(scanner.peekNext(), "shawty");
    ASSERT_FALSE(scanner.nextIs<short>());
    ASSERT_EQ(scanner.getNextAs<short>(), std::nullopt);

    ASSERT_EQ(scanner.peekNext(), "-32768");
    ASSERT_TRUE(scanner.nextIs<short>());
    ASSERT_EQ(scanner.getNextAs<short>(), -32768);
  
    ASSERT_EQ(scanner.peekNext(), "32767");
    ASSERT_TRUE(scanner.nextIs<short>());
    ASSERT_EQ(scanner.getNextAs<short>(), 32767);

    ASSERT_EQ(scanner.peekNext(), "0");
    ASSERT_TRUE(scanner.nextIs<short>());
    ASSERT_EQ(scanner.getNextAs<short>(), 0);

    ASSERT_EQ(scanner.peekNext(), "-99999");
    ASSERT_FALSE(scanner.nextIs<short>());
    ASSERT_EQ(scanner.getNextAs<short>(), std::nullopt);

    ASSERT_EQ(scanner.peekNext(), "99999");
    ASSERT_FALSE(scanner.nextIs<short>());
    ASSERT_EQ(scanner.getNextAs<short>(), std::nullopt);

    ASSERT_EQ(scanner.getNext(), "BUFFER");

    ASSERT_EQ(scanner.peekPrev(), "99999");
    ASSERT_FALSE(scanner.prevIs<short>());
    ASSERT_EQ(scanner.getPrevAs<short>(), std::nullopt);

    ASSERT_EQ(scanner.peekPrev(), "-99999");
    ASSERT_FALSE(scanner.prevIs<short>());
    ASSERT_EQ(scanner.getPrevAs<short>(), std::nullopt);

    ASSERT_EQ(scanner.peekPrev(), "0");
    ASSERT_TRUE(scanner.prevIs<short>());
    ASSERT_EQ(scanner.getPrevAs<short>(), 0);

    ASSERT_EQ(scanner.peekPrev(), "32767");
    ASSERT_TRUE(scanner.prevIs<short>());
    ASSERT_EQ(scanner.getPrevAs<short>(), 32767);

    ASSERT_EQ(scanner.peekPrev(), "-32768");
    ASSERT_TRUE(scanner.prevIs<short>());
    ASSERT_EQ(scanner.getPrevAs<short>(), -32768);

    ASSERT_EQ(scanner.peekPrev(), "shawty");
    ASSERT_FALSE(scanner.prevIs<short>());
    ASSERT_EQ(scanner.getPrevAs<short>(), std::nullopt);
}

TEST(iscanner, getUShort) {
    scanner.clear();
    ASSERT_EQ(scanner.peekNext(), "ushorty");
    ASSERT_FALSE(scanner.nextIs<unsigned short>());
    ASSERT_EQ(scanner.getNextAs<unsigned short>(), std::nullopt);

    ASSERT_EQ(scanner.peekNext(), "-32768");
    ASSERT_FALSE(scanner.nextIs<unsigned short>());
    ASSERT_EQ(scanner.getNextAs<unsigned short>(), std::nullopt);

    ASSERT_EQ(scanner.peekNext(), "65535");
    ASSERT_TRUE(scanner.nextIs<unsigned short>());
    ASSERT_EQ(scanner.getNextAs<unsigned short>(), 65535);

    ASSERT_EQ(scanner.peekNext(), "0");
    ASSERT_TRUE(scanner.nextIs<unsigned short>());
    ASSERT_EQ(scanner.getNextAs<unsigned short>(), 0);

    ASSERT_EQ(scanner.peekNext(), "-99999");
    ASSERT_FALSE(scanner.nextIs<unsigned short>());
    ASSERT_EQ(scanner.getNextAs<unsigned short>(), std::nullopt);

    ASSERT_EQ(scanner.peekNext(), "99999");
    ASSERT_FALSE(scanner.nextIs<unsigned short>());
    ASSERT_EQ(scanner.getNextAs<unsigned short>(), std::nullopt);

    ASSERT_EQ(scanner.getNext(), "BUFFER");

    ASSERT_EQ(scanner.peekPrev(), "99999");
    ASSERT_FALSE(scanner.prevIs<unsigned short>());
    ASSERT_EQ(scanner.getPrevAs<unsigned short>(), std::nullopt);

    ASSERT_EQ(scanner.peekPrev(), "-99999");
    ASSERT_FALSE(scanner.prevIs<unsigned short>());
    ASSERT_EQ(scanner.getPrevAs<unsigned short>(), std::nullopt);

    ASSERT_EQ(scanner.peekPrev(), "0");
    ASSERT_TRUE(scanner.prevIs<unsigned short>());
    ASSERT_EQ(scanner.getPrevAs<unsigned short>(), 0);

    ASSERT_EQ(scanner.peekPrev(), "65535");
    ASSERT_TRUE(scanner.prevIs<unsigned short>());
    ASSERT_EQ(scanner.getPrevAs<unsigned short>(), 65535);

    ASSERT_EQ(scanner.peekPrev(), "-32768");
    ASSERT_FALSE(scanner.prevIs<unsigned short>());
    ASSERT_EQ(scanner.getPrevAs<unsigned short>(), std::nullopt);

    ASSERT_EQ(scanner.peekPrev(), "ushorty");
    ASSERT_FALSE(scanner.prevIs<unsigned short>());
    ASSERT_EQ(scanner.getPrevAs<unsigned short>(), std::nullopt);
}

TEST(iscanner, getInt) {
    scanner.clear();
    ASSERT_EQ(scanner.peekNext(), "inty");
    ASSERT_FALSE(scanner.nextIs<int>());
    ASSERT_EQ(scanner.getNextAs<int>(), std::nullopt);

    ASSERT_EQ(scanner.peekNext(), "-2147483648");
    ASSERT_TRUE(scanner.nextIs<int>());
    ASSERT_EQ(scanner.getNextAs<int>(), -2147483648);

    ASSERT_EQ(scanner.peekNext(), "2147483647");
    ASSERT_TRUE(scanner.nextIs<int>());
    ASSERT_EQ(scanner.getNextAs<int>(), 2147483647);

    ASSERT_EQ(scanner.peekNext(), "-9999999999");
    ASSERT_FALSE(scanner.nextIs<int>());
    ASSERT_EQ(scanner.getNextAs<int>(), std::nullopt);

    ASSERT_EQ(scanner.peekNext(), "9999999999");
    ASSERT_FALSE(scanner.nextIs<int>());
    ASSERT_EQ(scanner.getNextAs<int>(), std::nullopt);
    
    ASSERT_EQ(scanner.getNext(), "BUFFER");

    ASSERT_EQ(scanner.peekPrev(), "9999999999");
    ASSERT_FALSE(scanner.prevIs<int>());
    ASSERT_EQ(scanner.getPrevAs<int>(), std::nullopt);
    
    ASSERT_EQ(scanner.peekPrev(), "-9999999999");
    ASSERT_FALSE(scanner.prevIs<int>());
    ASSERT_EQ(scanner.getPrevAs<int>(), std::nullopt);

    ASSERT_EQ(scanner.peekPrev(), "2147483647");
    ASSERT_TRUE(scanner.prevIs<int>());
    ASSERT_EQ(scanner.getPrevAs<int>(), 2147483647);

    ASSERT_EQ(scanner.peekPrev(), "-2147483648");
    ASSERT_TRUE(scanner.prevIs<int>());
    ASSERT_EQ(scanner.getPrevAs<int>(), -2147483648);

    ASSERT_EQ(scanner.peekPrev(), "inty");
    ASSERT_FALSE(scanner.prevIs<int>());
    ASSERT_EQ(scanner.getPrevAs<int>(), std::nullopt);
}

TEST(iscanner, getUInt) {
    scanner.clear();
    ASSERT_EQ(scanner.peekNext(), "uinty");
    ASSERT_FALSE(scanner.nextIs<unsigned int>());
    ASSERT_EQ(scanner.getNextAs<unsigned int>(), std::nullopt);

    ASSERT_EQ(scanner.peekNext(), "-2147483648");
    ASSERT_FALSE(scanner.nextIs<unsigned int>());
    ASSERT_EQ(scanner.getNextAs<unsigned int>(), std::nullopt);

    ASSERT_EQ(scanner.peekNext(), "4294967295");
    ASSERT_TRUE(scanner.nextIs<unsigned int>());
    ASSERT_EQ(scanner.getNextAs<unsigned int>(), 4294967295);

    ASSERT_EQ(scanner.peekNext(), "-9999999999");
    ASSERT_FALSE(scanner.nextIs<unsigned int>());
    ASSERT_EQ(scanner.getNextAs<unsigned int>(), std::nullopt);

    ASSERT_EQ(scanner.peekNext(), "9999999999");
    ASSERT_FALSE(scanner.nextIs<unsigned int>());
    ASSERT_EQ(scanner.getNextAs<unsigned int>(), std::nullopt);
    
    ASSERT_EQ(scanner.getNext(), "BUFFER");

    ASSERT_EQ(scanner.peekPrev(), "9999999999");
    ASSERT_FALSE(scanner.prevIs<unsigned int>());
    ASSERT_EQ(scanner.getPrevAs<unsigned int>(), std::nullopt);

    ASSERT_EQ(scanner.peekPrev(), "-9999999999");
    ASSERT_FALSE(scanner.prevIs<unsigned int>());
    ASSERT_EQ(scanner.getPrevAs<unsigned int>(), std::nullopt);

    ASSERT_EQ(scanner.peekPrev(), "4294967295");
    ASSERT_TRUE(scanner.prevIs<unsigned int>());
    ASSERT_EQ(scanner.getPrevAs<unsigned int>(), 4294967295);

    ASSERT_EQ(scanner.peekPrev(), "-2147483648");
    ASSERT_FALSE(scanner.prevIs<unsigned int>());
    ASSERT_EQ(scanner.getPrevAs<unsigned int>(), std::nullopt);

    ASSERT_EQ(scanner.peekPrev(), "uinty");
    ASSERT_FALSE(scanner.prevIs<unsigned int>());
    ASSERT_EQ(scanner.getPrevAs<unsigned int>(), std::nullopt);
}

//Because on my machine long and long long are the same number of bits, I will not be retesting for long long and unsigned long long
TEST(iscanner, getLong) {
    scanner.clear();
    ASSERT_EQ(scanner.peekNext(), "longy");
    ASSERT_FALSE(scanner.nextIs<long>());
    ASSERT_EQ(scanner.getNextAs<long>(), std::nullopt);

    ASSERT_EQ(scanner.peekNext(), "-9223372036854775808");
    ASSERT_TRUE(scanner.nextIs<long>());
    ASSERT_EQ(scanner.getNextAs<long>(), LONG_MIN);

    ASSERT_EQ(scanner.peekNext(), "9223372036854775807");
    ASSERT_TRUE(scanner.nextIs<long>());
    ASSERT_EQ(scanner.getNextAs<long>(), LONG_MAX);

    ASSERT_EQ(scanner.peekNext(), "-9999999999999999999");
    ASSERT_FALSE(scanner.nextIs<long>());
    ASSERT_EQ(scanner.getNextAs<long>(), std::nullopt);

    ASSERT_EQ(scanner.peekNext(), "9999999999999999999");
    ASSERT_FALSE(scanner.nextIs<long>());
    ASSERT_EQ(scanner.getNextAs<long>(), std::nullopt);

    ASSERT_EQ(scanner.getNext(), "BUFFER");

    ASSERT_EQ(scanner.peekPrev(), "9999999999999999999");
    ASSERT_FALSE(scanner.prevIs<long>());
    ASSERT_EQ(scanner.getPrevAs<long>(), std::nullopt);

    ASSERT_EQ(scanner.peekPrev(), "-9999999999999999999");
    ASSERT_FALSE(scanner.prevIs<long>());
    ASSERT_EQ(scanner.getPrevAs<long>(), std::nullopt);

    ASSERT_EQ(scanner.peekPrev(), "9223372036854775807");
    ASSERT_TRUE(scanner.prevIs<long>());
    ASSERT_EQ(scanner.getPrevAs<long>(), LONG_MAX);

    ASSERT_EQ(scanner.peekPrev(), "-9223372036854775808");
    ASSERT_TRUE(scanner.prevIs<long>());
    ASSERT_EQ(scanner.getPrevAs<long>(), LONG_MIN);

    ASSERT_EQ(scanner.peekPrev(), "longy");
    ASSERT_FALSE(scanner.prevIs<long>());
    ASSERT_EQ(scanner.getPrevAs<long>(), std::nullopt);
}

TEST(iscanner, getULong) {
    scanner.clear();
    ASSERT_EQ(scanner.peekNext(), "ulongy");
    ASSERT_FALSE(scanner.nextIs<unsigned long>());
    ASSERT_EQ(scanner.getNextAs<unsigned long>(), std::nullopt);

    ASSERT_EQ(scanner.peekNext(), "-9223372036854775808");
    ASSERT_FALSE(scanner.nextIs<unsigned long>());
    ASSERT_EQ(scanner.getNextAs<unsigned long>(), std::nullopt);

    ASSERT_EQ(scanner.peekNext(), "18446744073709551615");
    ASSERT_TRUE(scanner.nextIs<unsigned long>());
    ASSERT_EQ(scanner.getNextAs<unsigned long>(), 18446744073709551615UL);
    
    ASSERT_EQ(scanner.peekNext(), "-9999999999999999999");
    ASSERT_FALSE(scanner.nextIs<unsigned long>());
    ASSERT_EQ(scanner.getNextAs<unsigned long>(), std::nullopt);

    ASSERT_EQ(scanner.peekNext(), "99999999999999999999");
    ASSERT_FALSE(scanner.nextIs<unsigned long>());
    ASSERT_EQ(scanner.getNextAs<unsigned long>(), std::nullopt);

    ASSERT_EQ(scanner.getNext(), "BUFFER");

    ASSERT_EQ(scanner.peekPrev(), "99999999999999999999");
    ASSERT_FALSE(scanner.prevIs<unsigned long>());
    ASSERT_EQ(scanner.getPrevAs<unsigned long>(), std::nullopt);

    ASSERT_EQ(scanner.peekPrev(), "-9999999999999999999");
    ASSERT_FALSE(scanner.prevIs<unsigned long>());
    ASSERT_EQ(scanner.getPrevAs<unsigned long>(), std::nullopt);

    ASSERT_EQ(scanner.peekPrev(), "18446744073709551615");
    ASSERT_TRUE(scanner.prevIs<unsigned long>());
    ASSERT_EQ(scanner.getPrevAs<unsigned long>(), 18446744073709551615UL);

    ASSERT_EQ(scanner.peekPrev(), "-9223372036854775808");
    ASSERT_FALSE(scanner.prevIs<unsigned long>());
    ASSERT_EQ(scanner.getPrevAs<unsigned long>(), std::nullopt);

    ASSERT_EQ(scanner.peekPrev(), "ulongy");
    ASSERT_FALSE(scanner.prevIs<unsigned long>());
    ASSERT_EQ(scanner.getPrevAs<unsigned long>(), std::nullopt);
}

TEST(iscanner, getFloat) {
    scanner.clear();
    ASSERT_EQ(scanner.peekNext(), "floaty");
    ASSERT_FALSE(scanner.nextIs<float>());
    ASSERT_EQ(scanner.getNextAs<float>(), std::nullopt);

    ASSERT_EQ(scanner.peekNext(), "235.295");
    ASSERT_TRUE(scanner.nextIs<float>());
    ASSERT_REL_NEAR(*scanner.getNextAs<float>(), 235.295, 0.000001);

    ASSERT_EQ(scanner.peekNext(), "4033.084");
    ASSERT_TRUE(scanner.nextIs<float>());
    ASSERT_REL_NEAR(*scanner.getNextAs<float>(), 4033.084, 0.000001);

    ASSERT_EQ(scanner.peekNext(), "34.93469");
    ASSERT_TRUE(scanner.nextIs<float>());
    ASSERT_REL_NEAR(*scanner.getNextAs<float>(), 34.93469, 0.000001);

    ASSERT_EQ(scanner.getNext(), "BUFFER");

    ASSERT_EQ(scanner.peekPrev(), "34.93469");
    ASSERT_TRUE(scanner.prevIs<float>());
    ASSERT_REL_NEAR(*scanner.getPrevAs<float>(), 34.93469, 0.000001);
    
    ASSERT_EQ(scanner.peekPrev(), "4033.084");
    ASSERT_TRUE(scanner.prevIs<float>());
    ASSERT_REL_NEAR(*scanner.getPrevAs<float>(), 4033.084, 0.000001);

    ASSERT_EQ(scanner.peekPrev(), "235.295");
    ASSERT_TRUE(scanner.prevIs<float>());
    ASSERT_REL_NEAR(*scanner.getPrevAs<float>(), 235.295, 0.000001);
}

TEST(iscanner, getDouble) {
    scanner.clear();
    ASSERT_EQ(scanner.peekNext(), "doubly");
    ASSERT_FALSE(scanner.nextIs<double>());
    ASSERT_EQ(scanner.getNextAs<double>(), std::nullopt);

    ASSERT_EQ(scanner.peekNext(), "9.2287681742749");
    ASSERT_TRUE(scanner.nextIs<double>());
    ASSERT_REL_NEAR(*scanner.getNextAs<double>(), 9.2287681742749, 0.000001);

    ASSERT_EQ(scanner.peekNext(), "484705.88404289");
    ASSERT_TRUE(scanner.nextIs<double>());
    ASSERT_REL_NEAR(*scanner.getNextAs<double>(), 484705.88404289, 0.000001);

    ASSERT_EQ(scanner.peekNext(), "3474.1193464539");
    ASSERT_TRUE(scanner.nextIs<double>());
    ASSERT_REL_NEAR(*scanner.getNextAs<double>(), 3474.1193464539, 0.000001);

    ASSERT_EQ(scanner.getNext(), "BUFFER");

    ASSERT_EQ(scanner.peekPrev(), "3474.1193464539");
    ASSERT_TRUE(scanner.prevIs<double>());
    ASSERT_REL_NEAR(*scanner.getPrevAs<double>(), 3474.1193464539, 0.000001);

    ASSERT_EQ(scanner.peekPrev(), "484705.88404289");
    ASSERT_TRUE(scanner.prevIs<double>());
    ASSERT_REL_NEAR(*scanner.getPrevAs<double>(), 484705.88404289, 0.000001);

    ASSERT_EQ(scanner.peekPrev(), "9.2287681742749");
    ASSERT_TRUE(scanner.prevIs<double>());
    ASSERT_REL_NEAR(*scanner.getPrevAs<double>(), 9.2287681742749, 0.000001);
}

TEST(iscanner, getLongDouble) {
    scanner.clear();
    ASSERT_EQ(scanner.peekNext(), "longdoubly");
    ASSERT_FALSE(scanner.nextIs<long double>());
    ASSERT_EQ(scanner.getNextAs<long double>(), std::nullopt);

    ASSERT_EQ(scanner.peekNext(), "9.2287681742749");
    ASSERT_TRUE(scanner.nextIs<long double>());
    ASSERT_REL_NEAR(*scanner.getNextAs<long double>(), 9.2287681742749, 0.000001);

    ASSERT_EQ(scanner.peekNext(), "484705.88404289");
    ASSERT_TRUE(scanner.nextIs<long double>());
    ASSERT_REL_NEAR(*scanner.getNextAs<long double>(), 484705.88404289, 0.000001);

    ASSERT_EQ(scanner.peekNext(), "3474.1193464539");
    ASSERT_TRUE(scanner.nextIs<long double>());
    ASSERT_REL_NEAR(*scanner.getNextAs<long double>(), 3474.1193464539, 0.000001);

    ASSERT_EQ(scanner.getNext(), "BUFFER");

    ASSERT_EQ(scanner.peekPrev(), "3474.1193464539");
    ASSERT_TRUE(scanner.prevIs<long double>());
    ASSERT_REL_NEAR(*scanner.getPrevAs<long double>(), 3474.1193464539, 0.000001);

    ASSERT_EQ(scanner.peekPrev(), "484705.88404289");
    ASSERT_TRUE(scanner.prevIs<long double>());
    ASSERT_REL_NEAR(*scanner.getPrevAs<long double>(), 484705.88404289, 0.000001);

    ASSERT_EQ(scanner.peekPrev(), "9.2287681742749");
    ASSERT_TRUE(scanner.prevIs<long double>());
    ASSERT_REL_NEAR(*scanner.getPrevAs<long double>(), 9.2287681742749, 0.000001);
}