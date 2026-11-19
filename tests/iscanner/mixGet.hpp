#pragma once

#include <testpp/testpp.hpp>
#include "../../include/iscanner.hpp"

#include "global.hpp"










TEST(iscanner, getNext_PrevMix) {
    scanner.clear();

    ASSERT_EQ(scanner.getNext(), "Playing");
    ASSERT_EQ(scanner.getPrev(), "");
    ASSERT_EQ(scanner.getNext(), "Playing");
    ASSERT_EQ(scanner.getNext(), "Their");
    ASSERT_EQ(scanner.getNext(), "Own");
    ASSERT_EQ(scanner.getNext(), "Little");
    ASSERT_EQ(scanner.getPrev(), "Own");
    ASSERT_EQ(scanner.getPrev(), "Their");
    ASSERT_EQ(scanner.getNext(), "Own");
    
    scanner.seekg(scanner.size());
    ASSERT_EQ(scanner.getNext(), "Games");
}

TEST(iscanner, getPrev_NextMix) {
    scanner.clear();

    ASSERT_EQ(scanner.getNext(), "Everyone");
    ASSERT_EQ(scanner.getNext(), "Here");
    ASSERT_EQ(scanner.getNext(), "Has");
    ASSERT_EQ(scanner.getNext(), "Their");
    ASSERT_EQ(scanner.getNext(), "Own");
    ASSERT_EQ(scanner.getNext(), "Role");

    ASSERT_EQ(scanner.getPrev(), "Own");
    ASSERT_EQ(scanner.getNext(), "Role");

    ASSERT_EQ(scanner.getPrev(), "Own");
    ASSERT_EQ(scanner.getPrev(), "Their");
    ASSERT_EQ(scanner.getPrev(), "Has");
    ASSERT_EQ(scanner.getNext(), "Their");
    ASSERT_EQ(scanner.getNext(), "Own");
    ASSERT_EQ(scanner.getNext(), "Role");

    scanner.seekg(1, std::ios::beg);
    ASSERT_EQ(scanner.getNext(), "Everyone");
    scanner.seekg(1, std::ios::beg);
    ASSERT_EQ(scanner.getPrev(), "Everyone");
}