#pragma once

#include <testpp/testpp.hpp>

#include "../../include/iscanner.hpp"
#include "global.hpp"

#include <iostream>

inline TEST(iscanner, seekg) {
    scanner.clear();
    
    ASSERT_EQ(scanner.getNext(), "Ok"); //4
    ASSERT_EQ(scanner.getNext(), "So"); //5
    ASSERT_EQ(scanner.getNext(), "Bob"); //6
    ASSERT_EQ(scanner.size(), 10);

    scanner.seekg(0, std::ios::beg);
    ASSERT_EQ(scanner.tellg(), 0);
    scanner.seekg(10);
    ASSERT_EQ(scanner.tellg(), 10);
    scanner.seekg(100);
    ASSERT_EQ(scanner.tellg(), 10);

    scanner.seekg(-500);
    ASSERT_EQ(scanner.tellg(), 0);
}
inline TEST(iscanner, clear) {
    scanner.clear();

    ASSERT_EQ(scanner.getNext(), "I"); //7
    ASSERT_EQ(scanner.getNext(), "Ignore"); //8
    ASSERT_EQ(scanner.getNext(), "I'm"); //9
    
    ASSERT_NE(scanner.tellg(), 0);
    ASSERT_NE(scanner.size(), 0);
    ASSERT_EQ(scanner.tellg(), scanner.size());

    scanner.clear();
    ASSERT_EQ(scanner.tellg(), 0);
    ASSERT_EQ(scanner.size(), 0);
    ASSERT_EQ(scanner.tellg(), scanner.size());
}

TEST(iscanner, getNextInMiddleOfToken) {
    scanner.clear();

    ASSERT_EQ(scanner.getNext(), "1_hippopotomonstrosesquippedaliophobia"); //29
    ASSERT_EQ(scanner.tellg(), 39);

    scanner.seekg(12, std::ios::beg);
    ASSERT_EQ(scanner.getNext(), "1_hippopotomonstrosesquippedaliophobia"); //29

    ASSERT_EQ(scanner.getNext(), "2_meowwwwww"); //30
}



TEST(iscanner, getPrevInMiddleOfToken) {
    scanner.clear();

    ASSERT_EQ(scanner.getNext(), "3_hippopotomonstrosesquippedaliophobia"); //31
    ASSERT_EQ(scanner.tellg(), 39);
    ASSERT_EQ(scanner.getNext(), "4_meowwwwww"); //32

    scanner.seekg(12, std::ios::beg);
    ASSERT_EQ(scanner.getPrev(), "3_hippopotomonstrosesquippedaliophobia"); //31
}


TEST(iscanner, mixGetNextPrev_InMiddleOfToken) {
    scanner.clear();

    ASSERT_EQ(scanner.getNext(), "5_hippopotomonstrosesquippedaliophobia"); //33
    ASSERT_EQ(scanner.getNext(), "6_meowwwwww"); //34
    ASSERT_EQ(scanner.tellg(), 51);

    scanner.seekg(1, std::ios::beg);
    ASSERT_EQ(scanner.getPrev(), "5_hippopotomonstrosesquippedaliophobia"); //33
    ASSERT_EQ(scanner.getNext(), "6_meowwwwww"); //34

    scanner.seekg(45, std::ios::beg);
    ASSERT_EQ(scanner.getPrev(), "6_meowwwwww"); //34
}