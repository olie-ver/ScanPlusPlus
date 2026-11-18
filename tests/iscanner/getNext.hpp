#pragma once

#include <testpp/testpp.hpp>

#include "../../include/iscanner.hpp"
#include "global.hpp"

inline TEST(iscanner, getNext) {
    scanner.clear();
    ASSERT_EQ(scanner.getNext(), "Hi");
    ASSERT_EQ(scanner.getNext(), "My");
    ASSERT_EQ(scanner.getNext(), "And");
}

inline TEST(iscanner, getNext_seekToBeginning) {
    scanner.seekg(0, std::ios::beg);

    ASSERT_EQ(scanner.tellg(), 0);
    ASSERT_EQ(scanner.getNext(), "Hi");
    ASSERT_EQ(scanner.getNext(), "My");
    ASSERT_EQ(scanner.getNext(), "And");
}