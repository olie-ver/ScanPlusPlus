#include <testpp/testpp.hpp>

#include "../../include/iscanner.hpp"
#include "global.hpp"







TEST(iscanner, getPrev) {
    // std::cout << "STARTING ISCANNER GETPREV()" << std::endl;
    scanner.clear();

    ASSERT_EQ(scanner.getNext(), "Everyone");
    ASSERT_EQ(scanner.getNext(), "Here");
    ASSERT_EQ(scanner.getNext(), "Is");
    ASSERT_EQ(scanner.getNext(), "All");
    ASSERT_EQ(scanner.getNext(), "The");
    
    ASSERT_EQ(scanner.getNext(), "Same");

    // std::cout << "LAST GETNEXT() " << std::endl;

    ASSERT_EQ(scanner.getPrev(), "The");
    ASSERT_EQ(scanner.getPrev(), "All");
    ASSERT_EQ(scanner.getPrev(), "Is");
    ASSERT_EQ(scanner.getPrev(), "Here");
    ASSERT_EQ(scanner.getPrev(), "Everyone");
    ASSERT_EQ(scanner.getPrev(), "");
}