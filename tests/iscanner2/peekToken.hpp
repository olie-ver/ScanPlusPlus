#pragma once

#include <testpp/testpp.hpp>
#include "../../include/iscanner2.hpp"
#include "global.hpp"


















TEST(iscanner, peekNext) {
    scanner.clear();

    ASSERT_EQ(scanner.peekNext(), "Peek_Next"); //35
    ASSERT_EQ(scanner.tellg(), 0);
    ASSERT_EQ(scanner.getNext(), "Peek_Next"); //35 
    ASSERT_EQ(scanner.tellg(), 10);
    ASSERT_EQ(scanner.peekNext(), "Peek_Second"); //36
    ASSERT_EQ(scanner.tellg(), 10);
    ASSERT_EQ(scanner.getNext(), "Peek_Second"); //36
    ASSERT_EQ(scanner.tellg(), 22);

    scanner.seekg(5, std::ios::beg);
    ASSERT_EQ(scanner.peekNext(), "Peek_Next"); //35
}

TEST(iscanner, peekPrev) {
    scanner.clear();

    ASSERT_EQ(scanner.peekPrev(), ""); 
    ASSERT_EQ(scanner.getNext(), "pawn"); //37
    ASSERT_EQ(scanner.peekPrev(), "");
    ASSERT_EQ(scanner.getNext(), "knight"); //38
    ASSERT_EQ(scanner.peekPrev(), "pawn"); //37
    ASSERT_EQ(scanner.getNext(), "rook"); //39
    ASSERT_EQ(scanner.peekPrev(), "knight"); //38
    ASSERT_EQ(scanner.getNext(), "bishop"); //40
    ASSERT_EQ(scanner.peekPrev(), "rook"); //39
    ASSERT_EQ(scanner.getNext(), "king"); //41
    ASSERT_EQ(scanner.peekPrev(), "bishop"); //40
    ASSERT_EQ(scanner.getNext(), "queen"); //42
    ASSERT_EQ(scanner.peekPrev(), "king"); //41
}

TEST(iscanner, peekPrev_NextMix) {
    scanner.clear();

    ASSERT_EQ(scanner.peekNext(), "1"); //43
    ASSERT_EQ(scanner.peekPrev(), "");
    ASSERT_EQ(scanner.getNext(), "1"); //1 //43

    ASSERT_EQ(scanner.peekNext(), "2"); //44
    ASSERT_EQ(scanner.peekPrev(), "");
    ASSERT_EQ(scanner.getNext(), "2"); //2 //44

    ASSERT_EQ(scanner.peekNext(), "3"); //45
    ASSERT_EQ(scanner.peekPrev(), "1"); //43
    ASSERT_EQ(scanner.getNext(), "3"); //3  //45

    ASSERT_EQ(scanner.getNext(), "4"); //4 //46
    ASSERT_EQ(scanner.peekPrev(), "3"); //45

    ASSERT_EQ(scanner.peekPrev(), "3"); //45
    ASSERT_EQ(scanner.getNext(), "5"); //5 //47
    ASSERT_EQ(scanner.getNext(), "6"); //6 //48
    ASSERT_EQ(scanner.peekPrev(), "5"); //47

    ASSERT_EQ(scanner.getPrev(), "5"); //5 //47

    ASSERT_EQ(scanner.peekPrev(), "4"); //46
    ASSERT_EQ(scanner.peekNext(), "6"); //48
    ASSERT_EQ(scanner.getNext(), "6"); //6 //48

    ASSERT_EQ(scanner.peekPrev(), "5"); //47
    ASSERT_EQ(scanner.getPrev(), "5"); //5 //47
    ASSERT_EQ(scanner.peekNext(), "6"); //48

    ASSERT_EQ(scanner.getPrev(), "4"); //4 //46
    ASSERT_EQ(scanner.peekNext(), "5"); //47
    ASSERT_EQ(scanner.peekPrev(), "3"); //45

    ASSERT_EQ(scanner.getPrev(), "3"); //3 //45
}