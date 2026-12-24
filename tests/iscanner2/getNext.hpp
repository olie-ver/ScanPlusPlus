#pragma once

#include <testpp/testpp.hpp>

#include "../../include/iscanner2.hpp"
#include "global.hpp"

inline TEST(iscanner, getNext) {
    scanner.clear();
    ASSERT_EQ(scanner.getNext(), "Hi"); //1
    ASSERT_EQ(scanner.getNext(), "My"); //2
    ASSERT_EQ(scanner.getNext(), "And"); //3
}

inline TEST(iscanner, getNext_seekToBeginning) {
    scanner.seekg(0, std::ios::beg);

    ASSERT_EQ(scanner.tellg(), 0);
    ASSERT_EQ(scanner.getNext(), "Hi"); //1
    ASSERT_EQ(scanner.getNext(), "My"); //2
    ASSERT_EQ(scanner.getNext(), "And"); //3
}