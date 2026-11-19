#pragma once

#include <testpp/testpp.hpp>
#include "../../include/iscanner.hpp"
#include "global.hpp"














TEST(iscanner, getFirst) {
    scanner.clear();

    ASSERT_EQ(scanner.getFirst(), "");
    ASSERT_EQ(scanner.getNext(), "FIRST!!!");
    ASSERT_EQ(scanner.getNext(), "SECOND!!!");
    ASSERT_EQ(scanner.getFirst(), "FIRST!!!");
    ASSERT_EQ(scanner.getNext(), "SECOND!!!");
}

TEST(iscanner, getLast) {
    scanner.clear();

    ASSERT_EQ(scanner.getLast(), "");

    ASSERT_EQ(scanner.getNext(), "FIRST_TOKEN");
    ASSERT_EQ(scanner.getNext(), "SECOND_TOKEN");
    ASSERT_EQ(scanner.getNext(), "LAST_TOKEN");

    ASSERT_EQ(scanner.getPrev(), "SECOND_TOKEN");
    ASSERT_EQ(scanner.getLast(), "LAST_TOKEN");
    ASSERT_EQ(scanner.getPrev(), "SECOND_TOKEN");
    ASSERT_EQ(scanner.getPrev(), "FIRST_TOKEN");
}