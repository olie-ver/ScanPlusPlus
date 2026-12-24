#pragma once
#include <testpp/testpp.hpp>
#include "../../include/iscanner2.hpp"
#include "global.hpp"
























TEST(iscanner, hasByte) {
    scanner.clear();
    ASSERT_FALSE(scanner.hasNextByte());
    ASSERT_FALSE(scanner.hasPrevByte());

    ASSERT_EQ(scanner.getNext(), "Woohoo"); //49
    scanner.seekg(0, std::ios::beg);

    ASSERT_TRUE(scanner.hasNextByte());
    scanner.seekg(0, std::ios::end);
    ASSERT_TRUE(scanner.hasPrevByte());

    scanner.seekg(2, std::ios::beg);
    ASSERT_TRUE(scanner.hasPrevByte());

    scanner.clear();
    ASSERT_EQ(scanner.getNext(), "a"); //50
    scanner.seekg(0, std::ios::beg);
    ASSERT_TRUE(scanner.hasNextByte());
    ASSERT_FALSE(scanner.hasPrevByte());

    scanner.seekg(0, std::ios::end);
    ASSERT_TRUE(scanner.hasPrevByte());
}

TEST(iscanner, hasBool) {
    scanner.clear();

    ASSERT_EQ(scanner.peekNext(), "true"); //51
    ASSERT_TRUE(scanner.nextIs<bool>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "T"); //52
    ASSERT_TRUE(scanner.nextIs<bool>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "F"); //53
    ASSERT_TRUE(scanner.nextIs<bool>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "falSE"); //54
    ASSERT_TRUE(scanner.nextIs<bool>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "1"); //55
    ASSERT_TRUE(scanner.nextIs<bool>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "0"); //56
    ASSERT_TRUE(scanner.nextIs<bool>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "1235"); //57
    ASSERT_TRUE(scanner.nextIs<bool>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "-135"); //58
    ASSERT_TRUE(scanner.nextIs<bool>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "notABool"); //59
    ASSERT_FALSE(scanner.nextIs<bool>());
    ASSERT_EQ(scanner.getNext(), "notABool"); //59
    ASSERT_EQ(scanner.getNext(), "BUFFER"); //60

    ASSERT_EQ(scanner.peekPrev(), "notABool"); //59
    ASSERT_FALSE(scanner.prevIs<bool>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "-135"); //58
    ASSERT_TRUE(scanner.prevIs<bool>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "1235"); //57
    ASSERT_TRUE(scanner.prevIs<bool>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "0"); //56
    ASSERT_TRUE(scanner.prevIs<bool>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "1"); //55
    ASSERT_TRUE(scanner.prevIs<bool>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "falSE"); //54
    ASSERT_TRUE(scanner.prevIs<bool>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "F"); //53
    ASSERT_TRUE(scanner.prevIs<bool>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "T"); //52
    ASSERT_TRUE(scanner.prevIs<bool>());
    scanner.getPrev();
    ASSERT_EQ(scanner.peekPrev(), "true"); //51
    ASSERT_TRUE(scanner.prevIs<bool>());
    scanner.getPrev();
}

TEST(iscanner, hasShort) {
    scanner.clear();
    ASSERT_EQ(scanner.peekNext(), "shawty"); //61
    ASSERT_FALSE(scanner.nextIs<short>());
    scanner.getNext();

    ASSERT_EQ(scanner.peekNext(), "-32768"); //62
    ASSERT_TRUE(scanner.nextIs<short>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "32767"); //63
    ASSERT_TRUE(scanner.nextIs<short>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "0"); //64
    ASSERT_TRUE(scanner.nextIs<short>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "-99999"); //65
    ASSERT_FALSE(scanner.nextIs<short>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "99999"); //66
    ASSERT_FALSE(scanner.nextIs<short>());
    scanner.getNext();
    ASSERT_EQ(scanner.getNext(), "BUFFER"); //67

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
    ASSERT_EQ(scanner.peekNext(), "ushorty"); //68
    ASSERT_FALSE(scanner.nextIs<unsigned short>());
    scanner.getNext();

    ASSERT_EQ(scanner.peekNext(), "-32768"); //69
    ASSERT_FALSE(scanner.nextIs<unsigned short>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "65535"); //70
    ASSERT_TRUE(scanner.nextIs<unsigned short>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "0"); //71
    ASSERT_TRUE(scanner.nextIs<unsigned short>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "-99999"); //72
    ASSERT_FALSE(scanner.nextIs<unsigned short>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "99999"); //73
    ASSERT_FALSE(scanner.nextIs<unsigned short>());
    scanner.getNext();
    ASSERT_EQ(scanner.getNext(), "BUFFER"); //74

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
    ASSERT_EQ(scanner.peekNext(), "inty"); //75
    ASSERT_FALSE(scanner.nextIs<int>());
    scanner.getNext();

    ASSERT_EQ(scanner.peekNext(), "-2147483648"); //76
    ASSERT_TRUE(scanner.nextIs<int>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "2147483647"); //77
    ASSERT_TRUE(scanner.nextIs<int>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "-9999999999"); //78
    ASSERT_FALSE(scanner.nextIs<int>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "9999999999"); //79
    ASSERT_FALSE(scanner.nextIs<int>());
    scanner.getNext();
    ASSERT_EQ(scanner.getNext(), "BUFFER"); //80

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
    ASSERT_EQ(scanner.peekNext(), "uinty"); //81
    ASSERT_FALSE(scanner.nextIs<unsigned int>());
    scanner.getNext();

    ASSERT_EQ(scanner.peekNext(), "-2147483648"); //82
    ASSERT_FALSE(scanner.nextIs<unsigned int>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "4294967295"); //83
    ASSERT_TRUE(scanner.nextIs<unsigned int>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "-9999999999"); //84
    ASSERT_FALSE(scanner.nextIs<unsigned int>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "9999999999"); //85
    ASSERT_FALSE(scanner.nextIs<unsigned int>());
    scanner.getNext();
    ASSERT_EQ(scanner.getNext(), "BUFFER"); //86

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
    ASSERT_EQ(scanner.peekNext(), "longy"); //87
    ASSERT_FALSE(scanner.nextIs<long>());
    scanner.getNext();

    ASSERT_EQ(scanner.peekNext(), "-9223372036854775808"); //88
    ASSERT_TRUE(scanner.nextIs<long>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "9223372036854775807"); //89
    ASSERT_TRUE(scanner.nextIs<long>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "-9999999999999999999"); //90
    ASSERT_FALSE(scanner.nextIs<long>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "9999999999999999999"); //91
    ASSERT_FALSE(scanner.nextIs<long>());
    scanner.getNext();
    ASSERT_EQ(scanner.getNext(), "BUFFER"); //92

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
    ASSERT_EQ(scanner.peekNext(), "ulongy"); //93
    ASSERT_FALSE(scanner.nextIs<unsigned long>());
    scanner.getNext();

    ASSERT_EQ(scanner.peekNext(), "-9223372036854775808"); //94
    ASSERT_FALSE(scanner.nextIs<unsigned long>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "18446744073709551615"); //95 
    ASSERT_TRUE(scanner.nextIs<unsigned long>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "-9999999999999999999"); //96
    ASSERT_FALSE(scanner.nextIs<unsigned long>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "99999999999999999999"); //97
    ASSERT_FALSE(scanner.nextIs<unsigned long>());
    scanner.getNext();
    ASSERT_EQ(scanner.getNext(), "BUFFER"); //98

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
    ASSERT_EQ(scanner.peekNext(), "floaty"); //99
    ASSERT_FALSE(scanner.nextIs<float>());
    scanner.getNext();

    ASSERT_EQ(scanner.peekNext(), "235.295"); //100
    ASSERT_TRUE(scanner.nextIs<float>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "4033.084"); //101
    ASSERT_TRUE(scanner.nextIs<float>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "34.93469"); //102
    ASSERT_TRUE(scanner.nextIs<float>());
    scanner.getNext();
    ASSERT_EQ(scanner.getNext(), "BUFFER"); //103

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
    ASSERT_EQ(scanner.peekNext(), "doubly"); //104
    ASSERT_FALSE(scanner.nextIs<double>());
    scanner.getNext();

    ASSERT_EQ(scanner.peekNext(), "9.2287681742749"); //105
    ASSERT_TRUE(scanner.nextIs<double>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "484705.88404289"); //106
    ASSERT_TRUE(scanner.nextIs<double>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "3474.1193464539"); //107
    ASSERT_TRUE(scanner.nextIs<double>());
    scanner.getNext();
    ASSERT_EQ(scanner.getNext(), "BUFFER"); //108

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
    ASSERT_EQ(scanner.peekNext(), "longdoubly"); //109
    ASSERT_FALSE(scanner.nextIs<long double>());
    scanner.getNext();

    ASSERT_EQ(scanner.peekNext(), "9.2287681742749"); //110
    ASSERT_TRUE(scanner.nextIs<long double>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "484705.88404289"); //111
    ASSERT_TRUE(scanner.nextIs<long double>());
    scanner.getNext();
    ASSERT_EQ(scanner.peekNext(), "3474.1193464539"); //112
    ASSERT_TRUE(scanner.nextIs<long double>());
    scanner.getNext();
    ASSERT_EQ(scanner.getNext(), "BUFFER"); //113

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