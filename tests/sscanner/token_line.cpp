#include <testpp/testpp.hpp>
#include <iostream>

#include "../../include/scanpp/sscanner.hpp"

TEST(sscanner, getNextToken_Line) {
    std::string str = "\nThese tokens are on the first line\n";
    scanpp::sscanner scanner(str);
    size_t firstSize = str.size();

    ASSERT_EQ(scanner.getNext(), "These");
    ASSERT_EQ(scanner.getNext(), "tokens");
    ASSERT_EQ(scanner.getNextLine(), "These tokens are on the first line");

    str = "\nThese tokens are on the first line\nThese tokens are on the second line";
    scanner.swap(str);
    ASSERT_EQ(scanner.getNextByte(), std::byte{'\n'});
    ASSERT_EQ(scanner.getNext(), "These");
    ASSERT_EQ(scanner.getNext(), "tokens");
    ASSERT_EQ(scanner.getNext(), "are");
    ASSERT_EQ(scanner.getNext(), "on");
    ASSERT_EQ(scanner.getNext(), "the");
    ASSERT_EQ(scanner.getNext(), "first");
    ASSERT_EQ(scanner.getNext(), "line");
    std::cout << "\"" << str[scanner.tellg()] << "\"" << std::endl;
    ASSERT_EQ(scanner.getNextLine(), "These tokens are on the second line");

    scanner.seekg(str.find("line\n") + 4);

    ASSERT_EQ(scanner.getNextByte(), std::byte{'\n'});
    ASSERT_EQ(scanner.tellg(), firstSize);
    ASSERT_EQ(scanner.getNextLine(), "These tokens are on the second line");

    str = "This is the first line\r\nAnd this is the second line";
    scanner.swap(str);
    scanner.seekg(str.find('\r'));
    ASSERT_EQ(scanner.getNextLine(), "And this is the second line");

    str = "This is gonna be a hard test\r";
    scanner.swap(str);
    scanner.seekg(str.find('\r'));
    ASSERT_EQ(scanner.getNextLine(), "This is gonna be a hard test");
}

TEST(sscanner, getPrevToken_Line) {
    std::string str = "\nThese tokens are on the first line\r\nThese tokens are on the second line";
    scanpp::sscanner scanner(str);
    scanner.seekg(0, std::ios::end);

    ASSERT_EQ(scanner.getPrev(), "line");
    ASSERT_EQ(scanner.getPrev(), "second");
    ASSERT_EQ(scanner.getPrevLine(), "These tokens are on the second line");
    ASSERT_EQ(scanner.getPrevByte(), std::byte{'\n'});
    
    ASSERT_EQ(scanner.getPrev(), "line");
    ASSERT_EQ(scanner.getPrev(), "first");
    ASSERT_EQ(scanner.getPrev(), "the");
    ASSERT_EQ(scanner.getPrev(), "on");
    ASSERT_EQ(scanner.getPrev(), "are");
    ASSERT_EQ(scanner.getPrev(), "tokens");
    ASSERT_EQ(scanner.getPrev(), "These");
    ASSERT_EQ(scanner.getPrevLine(), "");

    scanner.seekg(str.find("line\r\n") + 5);
    ASSERT_EQ(scanner.getNextByte(), std::byte{'\n'});
    ASSERT_EQ(scanner.getPrevLine(), "These tokens are on the first line");

    str = "This is the first line\r\nAnd this is the second line";
    scanner.swap(str);
    scanner.seekg(str.find('\r'));
    ASSERT_EQ(scanner.getPrevLine(), "This is the first line");

    str = "\rThis is gonna be a hard test";
    scanner.swap(str);
    scanner.seekg(1);
    ASSERT_EQ(scanner.getPrevLine(), "This is gonna be a hard test");
}

TEST(sscanner, test) {
    std::string str = "There are three lines\nThis is the second line\nThis is the third line";
    scanpp::sscanner scanner(str);
    ASSERT_EQ(scanner.getNextLine(), "There are three lines");
    ASSERT_EQ(scanner.getNextLine(), "This is the second line");
    ASSERT_EQ(scanner.getPrev(), "lines");

    scanner.seekg(0);
    ASSERT_EQ(scanner.getNextLine(), "There are three lines");
    ASSERT_EQ(scanner.getNextLine(), "This is the second line");
    ASSERT_EQ(scanner.getNext(), "This");
}