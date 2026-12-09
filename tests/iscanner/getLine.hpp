#pragma once
#include <testpp/testpp.hpp>
#include "global.hpp"
#include <iostream>
































TEST(iscanner, getNextLine) {
    scanner.clear();

    ASSERT_EQ(scanner.getNextLine(), "Wowee we're getting an entire line                  #getNextLine()");
    ASSERT_EQ(scanner.getNextLine(), "And this is another line we're getting what what");

    scanner.seekg(0, std::ios::beg);
    ASSERT_EQ(scanner.getNextLine(), "Wowee we're getting an entire line                  #getNextLine()");
    ASSERT_EQ(scanner.getNextLine(), "And this is another line we're getting what what");

    scanner.seekg(67, std::ios::beg);
    ASSERT_EQ(scanner.getNextLine(), "And this is another line we're getting what what");

    scanner.seekg(80, std::ios::beg);
    ASSERT_EQ(scanner.getNextLine(), "And this is another line we're getting what what");
}






TEST(iscanner, getFirstLine) {
    scanner.clear();

    ASSERT_EQ(scanner.getFirstLine(), "");
    ASSERT_EQ(scanner.getNextLine(), "This is the first line                              #getFirstLine()");
    
    ASSERT_EQ(scanner.getFirstLine(), "This is the first line                              #getFirstLine()");
    ASSERT_EQ(scanner.getNextLine(), "This is the next line.");
    ASSERT_EQ(scanner.getFirstLine(), "This is the first line                              #getFirstLine()");
}

TEST(iscanner, getLastLine) {
    scanner.clear();

    ASSERT_EQ(scanner.getLastLine(), "");
    ASSERT_EQ(scanner.getNextLine(), "This is the first last line                         #getLastLine()");
    ASSERT_EQ(scanner.getLastLine(), "This is the first last line                         #getLastLine()");
    ASSERT_EQ(scanner.getNextLine(), "This is the second last line.");
}

TEST(iscanner, getPrevLine) {
    scanner.clear();

    ASSERT_EQ(scanner.getPrevLine(), "");
    ASSERT_EQ(scanner.getNextLine(), "This will be the prev line after I get the next one #getPrevLine()");
    ASSERT_EQ(scanner.getNextLine(), "The previous line is the previous line");
    ASSERT_EQ(scanner.getPrevLine(), "This will be the prev line after I get the next one #getPrevLine()");
    ASSERT_EQ(scanner.getPrevLine(), "");
}

TEST(iscanner, mixGetLineToken) {
    scanner.clear();

    ASSERT_EQ(scanner.getNextLine(), "This test is gonna suck                             #mixGetLineToken()");
    scanner.seekg(0, std::ios::beg);

    ASSERT_EQ(scanner.getNext(), "This");
    ASSERT_EQ(scanner.getNext(), "test");
    ASSERT_EQ(scanner.getNext(), "is");
    ASSERT_EQ(scanner.getNext(), "gonna");
    ASSERT_EQ(scanner.getNext(), "suck");
    ASSERT_EQ(scanner.getNext(), "#mixGetLineToken()");

    scanner.seekg(0, std::ios::end);
    ASSERT_EQ(scanner.getPrev(), "#mixGetLineToken()");
    ASSERT_EQ(scanner.getPrev(), "suck");
    ASSERT_EQ(scanner.getPrev(), "gonna");
    ASSERT_EQ(scanner.getPrev(), "is");
    ASSERT_EQ(scanner.getPrev(), "test");
    ASSERT_EQ(scanner.getPrev(), "This");

    ASSERT_EQ(scanner.getNextLine(), "This test is gonna suck                             #mixGetLineToken()");

    scanner.seekg(0, std::ios::beg);

    ASSERT_EQ(scanner.getNext(), "This");
    ASSERT_EQ(scanner.getNext(), "test");
    ASSERT_EQ(scanner.getNextLine(), "This test is gonna suck                             #mixGetLineToken()");

    ASSERT_EQ(scanner.getLastLine(), "This test is gonna suck                             #mixGetLineToken()");
    ASSERT_EQ(scanner.getPrev(), "#mixGetLineToken()");
    ASSERT_EQ(scanner.getPrev(), "suck");
    ASSERT_EQ(scanner.getPrevLine(), "This test is gonna suck                             #mixGetLineToken()");

    scanner.seekg(0, std::ios::end);
    ASSERT_EQ(scanner.getNextLine(), "Here's another line to make it worse");
    ASSERT_EQ(scanner.getPrevLine(), "This test is gonna suck                             #mixGetLineToken()");
    ASSERT_EQ(scanner.getNext(), "Here's");
    ASSERT_EQ(scanner.getNext(), "another");
    ASSERT_EQ(scanner.getPrevLine(), "Here's another line to make it worse");
}


TEST(iscanner, emptyLine) {
    scanner.clear();

    ASSERT_EQ(scanner.getNextLine(), "The next three lines will be empty                  #emptyLines");

    ASSERT_EQ(scanner.getNextLine(), "");
    ASSERT_EQ(scanner.getNextLine(), "");
    ASSERT_EQ(scanner.getNextLine(), "");
    ASSERT_EQ(scanner.getPrevLine(), "");
    ASSERT_EQ(scanner.getFirstLine(), "The next three lines will be empty                  #emptyLines");
    ASSERT_EQ(scanner.getLastLine(), "");
}