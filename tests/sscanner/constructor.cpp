#include <testpp/testpp.hpp>

#include "../../include/sscanner.hpp"
#include <iostream>

TEST(sscanner, constructorString) {
    std::string str = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Integer egestas.";
    scanpp::sscanner scan1(str);
    ASSERT_EQ(str.size(), scan1.size());
    ASSERT_EQ(scan1.tellg(), 0);

    str = "Nulla mollis at justo molestie blandit. Maecenas ut enim iaculis risus condimentum viverra accumsan.";
    scanpp::sscanner scan2(str);
    ASSERT_EQ(str.size(), scan2.size());
    ASSERT_EQ(scan2.tellg(), 0);

    str = "";
    scanpp::sscanner scan3(str);
    ASSERT_EQ(str.size(), scan3.size());
    ASSERT_EQ(scan3.tellg(), 0);

    str = "          ";
    scanpp::sscanner scan4(str);
    ASSERT_EQ(str.size(), scan4.size());
    ASSERT_EQ(scan4.tellg(), 0); 

    str = "Hi there\0 it's nice to meet you";
    scanpp::sscanner scan5(str);
    ASSERT_EQ(str.size(), scan5.size());
    ASSERT_EQ(scan5.tellg(), 0);
}

// TEST(sscanner, constructorStringView) {
//     std::string_view str = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Integer egestas.";
//     scanpp::sscanner scan1(str);
//     ASSERT_EQ(str.size(), scan1.size());
//     ASSERT_EQ(scan1.tellg(), 0);

//     str = "Nulla mollis at justo molestie blandit. Maecenas ut enim iaculis risus condimentum viverra accumsan.";
//     scanpp::sscanner scan2(str);
//     ASSERT_EQ(str.size(), scan2.size());
//     ASSERT_EQ(scan2.tellg(), 0);

//     str = "";
//     scanpp::sscanner scan3(str);
//     ASSERT_EQ(str.size(), scan3.size());
//     ASSERT_EQ(scan3.tellg(), 0);

//     str = "          ";
//     scanpp::sscanner scan4(str);
//     ASSERT_EQ(str.size(), scan4.size());
//     ASSERT_EQ(scan4.tellg(), 0); 

//     str = "Hi there\0 it's nice to meet you";
//     scanpp::sscanner scan5(str);
//     ASSERT_EQ(str.size(), scan5.size());
//     ASSERT_EQ(scan5.tellg(), 0);
// }

// TEST(sscanner, constructorConstCharPointer) {
//     const char* str = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Integer egestas.";
//     scanpp::sscanner scan1(str);
//     ASSERT_EQ(73, scan1.size());
//     ASSERT_EQ(scan1.tellg(), 0);

//     str = "Nulla mollis at justo molestie blandit. Maecenas ut enim iaculis risus condimentum viverra accumsan.";
//     scanpp::sscanner scan2(str);
//     ASSERT_EQ(100, scan2.size());
//     ASSERT_EQ(scan2.tellg(), 0);

//     str = "";
//     scanpp::sscanner scan3(str);
//     ASSERT_EQ(0, scan3.size());
//     ASSERT_EQ(scan3.tellg(), 0);

//     str = "          ";
//     scanpp::sscanner scan4(str);
//     ASSERT_EQ(10, scan4.size());
//     ASSERT_EQ(scan4.tellg(), 0); 

//     str = "Hi there\0 it's nice to meet you";
//     scanpp::sscanner scan5(str);
//     ASSERT_EQ(8, scan5.size());
//     ASSERT_EQ(scan5.tellg(), 0);
// }

TEST(sscanner, constructor_stdCharArray) {
    std::array<char, 74> str{"Lorem ipsum dolor sit amet, consectetur adipiscing elit. Integer egestas."};
    scanpp::sscanner scan1(str);
    ASSERT_EQ(str.size(), scan1.size());
    ASSERT_EQ(scan1.tellg(), 0);

    std::array<char, 101> str2{"Nulla mollis at justo molestie blandit. Maecenas ut enim iaculis risus condimentum viverra accumsan."};
    scanpp::sscanner scan2(str2);
    ASSERT_EQ(str2.size(), scan2.size());
    ASSERT_EQ(scan2.tellg(), 0);

    std::array<char, 1> str3{""};
    scanpp::sscanner scan3(str3);
    ASSERT_EQ(str3.size(), scan3.size());
    ASSERT_EQ(scan3.tellg(), 0);

    std::array<char, 11> str4{"          "};
    scanpp::sscanner scan4(str4);
    ASSERT_EQ(str4.size(), scan4.size());
    ASSERT_EQ(scan4.tellg(), 0); 

    std::array<char, 32> str5{"Hi there\0 it's nice to meet you"};
    scanpp::sscanner scan5(str5);
    ASSERT_EQ(str5.size(), scan5.size());
    ASSERT_EQ(scan5.tellg(), 0);
}

// TEST(sscanner, constructorCharArray) {
//     char str[] = {'L', 'o', 'r', 'e', 'm', ' ', 'l', 'e', 'o', '.', '\0'};
//     scanpp::sscanner scan(str);
//     ASSERT_EQ(scan.size(), 10);

//     char st2[] = {'L', 'o', 'r', 'e', 'm', ' ', 'l', 'e', 'o', '.'};
//     scanpp::sscanner scan2(str);
//     ASSERT_EQ(scan2.size(), 10);
// }
