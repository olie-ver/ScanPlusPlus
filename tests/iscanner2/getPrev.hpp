#include <testpp/testpp.hpp>

#include "../../include/iscanner2.hpp"
#include "global.hpp"







TEST(iscanner, getPrev) {
    // std::cout << "STARTING ISCANNER GETPREV()" << std::endl;
    scanner.clear();

    ASSERT_EQ(scanner.getNext(), "Everyone"); //12
    ASSERT_EQ(scanner.getNext(), "Here"); //13
    ASSERT_EQ(scanner.getNext(), "Is"); //14
    ASSERT_EQ(scanner.getNext(), "All"); //15
    ASSERT_EQ(scanner.getNext(), "The"); //16
    
    ASSERT_EQ(scanner.getNext(), "Same"); //17

    // std::cout << "LAST GETNEXT() " << std::endl;

    ASSERT_EQ(scanner.getPrev(), "The"); //16
    ASSERT_EQ(scanner.getPrev(), "All"); //15
    ASSERT_EQ(scanner.getPrev(), "Is"); //14
    ASSERT_EQ(scanner.getPrev(), "Here"); //13
    ASSERT_EQ(scanner.getPrev(), "Everyone"); //12
    ASSERT_EQ(scanner.getPrev(), "");
}