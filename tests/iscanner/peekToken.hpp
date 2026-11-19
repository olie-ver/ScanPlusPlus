#pragma once

#include <testpp/testpp.hpp>
#include "../../include/iscanner.hpp"
#include "global.hpp"

















TEST(iscanner, peekFirst) {
    scanner.clear();

    ASSERT_EQ(scanner.getNext(), "Peek_First");
    ASSERT_EQ(scanner.getNext(), "Second");
    ASSERT_EQ(scanner.tellg(), 18);
    ASSERT_EQ(scanner.peekFirst(), "Peek_First");
    ASSERT_EQ(scanner.tellg(), 18);
}