#pragma once

#include <testpp/testpp.hpp>
#include "../../include/iscanner2.hpp"

#include "global.hpp"










TEST(iscanner, getNext_PrevMix) {
    scanner.clear();

    ASSERT_EQ(scanner.getNext(), "Playing"); //18
    ASSERT_EQ(scanner.getPrev(), "");
    ASSERT_EQ(scanner.getNext(), "Playing"); //18
    ASSERT_EQ(scanner.getNext(), "Their"); //19
    ASSERT_EQ(scanner.getNext(), "Own"); //20
    ASSERT_EQ(scanner.getNext(), "Little"); //21
    ASSERT_EQ(scanner.getPrev(), "Own"); //20
    ASSERT_EQ(scanner.getPrev(), "Their"); //19
    ASSERT_EQ(scanner.getNext(), "Own"); //20
    
    scanner.seekg(scanner.size());
    ASSERT_EQ(scanner.getNext(), "Games"); //22
}

TEST(iscanner, getPrev_NextMix) {
    scanner.clear();

    ASSERT_EQ(scanner.getNext(), "Everyone"); //1 23
    ASSERT_EQ(scanner.getNext(), "Here"); //2 24
    ASSERT_EQ(scanner.getNext(), "Has"); //3 25
    ASSERT_EQ(scanner.getNext(), "Their"); //4 26
    ASSERT_EQ(scanner.getNext(), "Own"); //5 27
    ASSERT_EQ(scanner.getNext(), "Role"); //6 28

    ASSERT_EQ(scanner.getPrev(), "Own"); //5 27
    ASSERT_EQ(scanner.getNext(), "Role"); //6 28

    ASSERT_EQ(scanner.getPrev(), "Own"); //5 27
    ASSERT_EQ(scanner.getPrev(), "Their"); //4 26
    ASSERT_EQ(scanner.getPrev(), "Has"); //3 25
    ASSERT_EQ(scanner.getNext(), "Their"); //4 26
    ASSERT_EQ(scanner.getNext(), "Own"); //5 27
    ASSERT_EQ(scanner.getNext(), "Role"); //6 28

    scanner.seekg(1, std::ios::beg);
    ASSERT_EQ(scanner.getNext(), "Everyone"); //23
    scanner.seekg(1, std::ios::beg);
    ASSERT_EQ(scanner.getPrev(), "Everyone"); //23
}