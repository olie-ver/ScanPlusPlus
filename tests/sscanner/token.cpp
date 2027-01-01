#include <testpp/testpp.hpp>
#include <iostream>

#include "../../include/scanpp/sscanner.hpp"

TEST(sscanner, getNext) {
    std::string str = "";
    scanpp::sscanner scanner(str);
    EXPECT_EQ(scanner.getNext(), "");
    EXPECT_EQ(scanner.tellg(), 0);

    str = "Hello world";
    scanner.swap(str);
    EXPECT_EQ(scanner.getNext(), "Hello");
    EXPECT_EQ(scanner.tellg(), 5);

    EXPECT_EQ(scanner.getNext(), "world");
    EXPECT_EQ(scanner.tellg(), str.size());

    str = "                    That was a lot of whitespace";
    scanner.swap(str);
    EXPECT_EQ(scanner.getNext(), "That");
    EXPECT_EQ(scanner.getNext(), "was");
    EXPECT_EQ(scanner.getNext(), "a");
    EXPECT_EQ(scanner.getNext(), "lot");
    EXPECT_EQ(scanner.getNext(), "of");
    EXPECT_EQ(scanner.getNext(), "whitespace");

    scanner.seekg(-5, std::ios::end);
    EXPECT_EQ(scanner.getNext(), "whitespace");

    str = "                    That ";
    scanner.seekg(23);
    EXPECT_EQ(scanner.getNext(), "That");

    str = "    a b   c     d e    f  g       ";
    scanner.swap(str);
    EXPECT_EQ(scanner.getNext(), "a");
    EXPECT_EQ(scanner.tellg(), 5);

    EXPECT_EQ(scanner.getNext(), "b");
    EXPECT_EQ(scanner.tellg(), 7);
    
    EXPECT_EQ(scanner.getNext(), "c");
    EXPECT_EQ(scanner.tellg(), 11);

    EXPECT_EQ(scanner.getNext(), "d");
    EXPECT_EQ(scanner.tellg(), 17);

    EXPECT_EQ(scanner.getNext(), "e");
    EXPECT_EQ(scanner.tellg(), 19);

    EXPECT_EQ(scanner.getNext(), "f");
    EXPECT_EQ(scanner.tellg(), 24);

    EXPECT_EQ(scanner.getNext(), "g");
    EXPECT_EQ(scanner.tellg(), 27);

    EXPECT_EQ(scanner.getNext(), "");
    EXPECT_EQ(scanner.tellg(), str.size());

    str = "a";
    scanner.swap(str);
    EXPECT_EQ(scanner.getNext(), "a");
    EXPECT_EQ(scanner.getNext(), "");

    str = "a ";
    scanner.swap(str);
    EXPECT_EQ(scanner.getNext(), "a");
    EXPECT_EQ(scanner.getNext(), "");
}

TEST(sscanner, getPrev) {
    std::string str = "";
    scanpp::sscanner scanner(str);
    EXPECT_EQ(scanner.getPrev(), "");
    scanner.seekg(0, std::ios::end);
    EXPECT_EQ(scanner.getPrev(), "");
    EXPECT_EQ(scanner.tellg(), 0);

    str = "world";
    scanner.swap(str);
    EXPECT_EQ(scanner.getPrev(), "");
    scanner.seekg(0, std::ios::end);
    EXPECT_EQ(scanner.getPrev(), "world");
    EXPECT_EQ(scanner.tellg(), 0);

    str = "Hello world";
    scanner.swap(str);
    EXPECT_EQ(scanner.getPrev(), "");
    scanner.seekg(0, std::ios::end);
    EXPECT_EQ(scanner.getPrev(), "world");
    EXPECT_EQ(scanner.tellg(), 6);

    scanner.seekg(5);
    EXPECT_EQ(scanner.getPrev(), "Hello");
    EXPECT_EQ(scanner.tellg(), 0);

    scanner.seekg(3);
    EXPECT_EQ(scanner.getPrev(), "Hello");
    EXPECT_EQ(scanner.tellg(), 0);

    str = "                    That was a lot of whitespace                   ";
    scanner.swap(str);
    scanner.seekg(0, std::ios::end);
    EXPECT_EQ(scanner.getPrev(), "whitespace");
    EXPECT_EQ(scanner.getPrev(), "of");
    EXPECT_EQ(scanner.getPrev(), "lot");
    EXPECT_EQ(scanner.getPrev(), "a");
    EXPECT_EQ(scanner.getPrev(), "was");
    EXPECT_EQ(scanner.getPrev(), "That");
    EXPECT_EQ(scanner.getPrev(), "");
    EXPECT_EQ(scanner.tellg(), 0);

    str = "a";
    scanner.swap(str);
    scanner.seekg(0, std::ios::end);
    EXPECT_EQ(scanner.tellg(), 1);
    EXPECT_EQ(scanner.getPrev(), "a");
    EXPECT_EQ(scanner.getPrev(), "");

    str = " a";
    scanner.swap(str);
    scanner.seekg(0, std::ios::end);
    EXPECT_EQ(scanner.tellg(), 2);
    EXPECT_EQ(scanner.getPrev(), "a");
    EXPECT_EQ(scanner.tellg(), 1);
    EXPECT_EQ(scanner.getPrev(), "");
}

TEST(sscanner, mixGetToken) {
    std::string str = "     This line  has   a lot of    words    ";
    scanpp::sscanner scanner(str);

    EXPECT_EQ(scanner.getNext(), "This");
    EXPECT_EQ(scanner.getPrev(), "");
    EXPECT_EQ(scanner.tellg(), 0);
    EXPECT_EQ(scanner.getNext(), "This");
    EXPECT_EQ(scanner.getNext(), "line");
    EXPECT_EQ(scanner.getNext(), "has");
    EXPECT_EQ(scanner.getNext(), "a");
    EXPECT_EQ(scanner.getPrev(), "has");
    EXPECT_EQ(scanner.getNext(), "a");
    EXPECT_EQ(scanner.getNext(), "lot");
    EXPECT_EQ(scanner.getPrev(), "a");
    EXPECT_EQ(scanner.getPrev(), "has");
    EXPECT_EQ(scanner.getPrev(), "line");

    scanner.seekg(0, std::ios::end);

    EXPECT_EQ(scanner.getPrev(), "words");
    EXPECT_EQ(scanner.getNext(), "");
    EXPECT_EQ(scanner.tellg(), str.size());
    EXPECT_EQ(scanner.getPrev(), "words");
    EXPECT_EQ(scanner.getPrev(), "of");
    EXPECT_EQ(scanner.getPrev(), "lot");
    EXPECT_EQ(scanner.getPrev(), "a");
    EXPECT_EQ(scanner.getPrev(), "has");
    EXPECT_EQ(scanner.getNext(), "a");
    EXPECT_EQ(scanner.getPrev(), "has");
    EXPECT_EQ(scanner.getPrev(), "line");
    EXPECT_EQ(scanner.getNext(), "has");
    EXPECT_EQ(scanner.getNext(), "a");
    EXPECT_EQ(scanner.getNext(), "lot");
}