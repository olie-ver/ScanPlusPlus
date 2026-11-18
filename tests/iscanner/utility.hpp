#pragma once

#include <testpp/testpp.hpp>

#include "../../include/iscanner.hpp"
#include "global.hpp"

#include <iostream>

inline TEST(iscanner, seekg) {
    scanner.clear();
    
    scanner.getNext();
    scanner.getNext();
    scanner.getNext();

    scanner.seekg(0, std::ios::beg);
    ASSERT_EQ(scanner.tellg(), 0);
    scanner.seekg(10);
    ASSERT_EQ(scanner.tellg(), 10);
    scanner.seekg(100);
    ASSERT_EQ(scanner.tellg(), 10);

    scanner.seekg(-500);
    ASSERT_EQ(scanner.tellg(), 0);
}