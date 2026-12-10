#include <testpp/testpp.hpp>

#include "../../include/sscanner.hpp"
#include <iostream>

TEST(scanner, mixGetFirst_GetPrev) {
    std::string str1 = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Integer egestas.";
    scanpp::sscanner scan1(str1);
    ASSERT_EQ(scan1.getFirst(), "Lorem");
    ASSERT_EQ(scan1.getPrev(), "");
}

TEST(scanner, mixGetLast_GetNext) {
    std::string str1 = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Integer egestas.";
    scanpp::sscanner scan1(str1);
    ASSERT_EQ(scan1.getLast(), "egestas.");
    ASSERT_EQ(scan1.getNext(), ""); 
    ASSERT_EQ(scan1.getPrev(), "egestas.");
}

TEST(scanner, mixGetNext_GetPrev) {
    std::string str1 = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Integer egestas.";
    scanpp::sscanner scan1(str1);
    ASSERT_EQ(scan1.getFirst(), "Lorem");
    ASSERT_EQ(scan1.getNext(), "ipsum");
    ASSERT_EQ(scan1.getPrev(), "Lorem");
    // std::cout << "GETPREV" << std::endl;
    ASSERT_EQ(scan1.getPrev(), "");
    // std::cout << scan1.tellg() << std::endl;
    ASSERT_EQ(scan1.getNext(), "Lorem");
}

TEST(scanner, mixGetPrev_GetNext) {
    std::string str1 = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Integer egestas.";
    scanpp::sscanner scan1(str1);
    ASSERT_EQ(scan1.getLast(), "egestas.");
    ASSERT_EQ(scan1.getPrev(), "Integer");
    ASSERT_EQ(scan1.getNext(), "egestas.");
    ASSERT_EQ(scan1.getNext(), "");
    ASSERT_EQ(scan1.getPrev(), "egestas.");
}