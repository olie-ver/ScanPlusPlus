#pragma once

#include <testpp/testpp.hpp>
#include "../../include/iscanner.hpp"
#include "global.hpp"

















TEST(iscanner, peekFirst) {
    scanner.clear();

    ASSERT_EQ(scanner.peekFirst(), "");
    ASSERT_EQ(scanner.getNext(), "Peek_First");
    ASSERT_EQ(scanner.getNext(), "Second");
    ASSERT_EQ(scanner.tellg(), 18);
    ASSERT_EQ(scanner.peekFirst(), "Peek_First");
    ASSERT_EQ(scanner.tellg(), 18);
}


TEST(iscanner, peekNext) {
    scanner.clear();

    ASSERT_EQ(scanner.peekNext(), "Peek_Next");
    ASSERT_EQ(scanner.tellg(), 0);
    ASSERT_EQ(scanner.getNext(), "Peek_Next");
    ASSERT_EQ(scanner.tellg(), 10);
    ASSERT_EQ(scanner.peekNext(), "Peek_Second");
    ASSERT_EQ(scanner.tellg(), 10);
    ASSERT_EQ(scanner.getNext(), "Peek_Second");
    ASSERT_EQ(scanner.tellg(), 22);

    scanner.seekg(5, std::ios::beg);
    ASSERT_EQ(scanner.peekNext(), "Peek_Next");
}

TEST(iscanner, peekLast) {
    scanner.clear();

    ASSERT_EQ(scanner.peekLast(), "");
    ASSERT_EQ(scanner.getNext(), "lollapalooza");
    ASSERT_EQ(scanner.tellg(), 13);
    ASSERT_EQ(scanner.peekLast(), "lollapalooza");
    ASSERT_EQ(scanner.getNext(), "totes");
    ASSERT_EQ(scanner.peekLast(), "totes");

    scanner.seekg(0, std::ios::beg);
    ASSERT_EQ(scanner.peekLast(), "totes");
    ASSERT_EQ(scanner.tellg(), 0);
}


TEST(iscanner, peekPrev) {
    scanner.clear();

    ASSERT_EQ(scanner.peekPrev(), "");
    ASSERT_EQ(scanner.getNext(), "pawn");
    ASSERT_EQ(scanner.peekPrev(), "");
    ASSERT_EQ(scanner.getNext(), "knight");
    ASSERT_EQ(scanner.peekPrev(), "pawn");
    ASSERT_EQ(scanner.getNext(), "rook");
    ASSERT_EQ(scanner.peekPrev(), "knight");
    ASSERT_EQ(scanner.getNext(), "bishop");
    ASSERT_EQ(scanner.peekPrev(), "rook");
    ASSERT_EQ(scanner.getNext(), "king");
    ASSERT_EQ(scanner.peekPrev(), "bishop");
    ASSERT_EQ(scanner.getNext(), "queen");
    ASSERT_EQ(scanner.peekPrev(), "king");
}

TEST(iscanner, peekPrev_NextMix) {
    scanner.clear();

    ASSERT_EQ(scanner.peekNext(), "1");
    ASSERT_EQ(scanner.peekPrev(), "");
    ASSERT_EQ(scanner.getNext(), "1"); //1

    ASSERT_EQ(scanner.peekNext(), "2");
    ASSERT_EQ(scanner.peekPrev(), "");
    ASSERT_EQ(scanner.getNext(), "2"); //2

    ASSERT_EQ(scanner.peekNext(), "3");
    ASSERT_EQ(scanner.peekPrev(), "1");
    ASSERT_EQ(scanner.getNext(), "3"); //3 

    ASSERT_EQ(scanner.getNext(), "4"); //4
    ASSERT_EQ(scanner.peekPrev(), "3");

    ASSERT_EQ(scanner.peekPrev(), "3");
    ASSERT_EQ(scanner.getNext(), "5"); //5
    ASSERT_EQ(scanner.getNext(), "6"); //6
    ASSERT_EQ(scanner.peekPrev(), "5");

    ASSERT_EQ(scanner.getPrev(), "5"); //5

    ASSERT_EQ(scanner.peekPrev(), "4");
    ASSERT_EQ(scanner.peekNext(), "6");
    ASSERT_EQ(scanner.getNext(), "6"); //6

    ASSERT_EQ(scanner.peekPrev(), "5");
    ASSERT_EQ(scanner.getPrev(), "5"); //5
    ASSERT_EQ(scanner.peekNext(), "6");

    ASSERT_EQ(scanner.getPrev(), "4"); //4
    ASSERT_EQ(scanner.peekNext(), "5");
    ASSERT_EQ(scanner.peekPrev(), "3");

    ASSERT_EQ(scanner.getPrev(), "3"); //3
}