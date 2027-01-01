#include <testpp/testpp.hpp>
#include <iostream>
#include "../split.hpp"

#include "../../include/scanpp/fscanner.hpp"

TEST(fscanner, getNextAs) {
    scanpp::fscanner scanner("tests/fscanner/files/values.txt");
    std::ifstream stream("tests/fscanner/files/values.txt");
    std::string str;
    str.resize(scanner.size());
    stream.read(str.data(), scanner.size());

    size_t numTokens = split(str).size();
    for (size_t i = 0; i < numTokens; i++) {
        size_t lineNum = i / 5;
        if (lineNum == 0) { //bool 0
            EXPECT_TRUE(scanner.nextIs<bool>());
            EXPECT_TRUE(*scanner.getNextAs<bool>());
        } else if (lineNum == 1) { //bool 1
            EXPECT_TRUE(scanner.nextIs<bool>());
            EXPECT_FALSE(*scanner.getNextAs<bool>());
        } else if (lineNum == 2) { //int8 2
            for (size_t j = 0; j < 3; j++) {
                EXPECT_TRUE(scanner.nextIs<int8_t>());
                scanner.getNext();
                i++;
            }
            for (size_t j = 0; j < 2; j++) {
                EXPECT_FALSE(scanner.nextIs<int8_t>());
                scanner.getNext();
                i++;
            }
            i--; //to account for the extra i++ at the end of the loop
        } else if (lineNum == 3) { //uint8 3
            for (size_t j = 0; j < 3; j++) {
                EXPECT_TRUE(scanner.nextIs<uint8_t>());
                scanner.getNext();
                i++;
            }
            for (size_t j = 0; j < 2; j++) {
                EXPECT_FALSE(scanner.nextIs<uint8_t>());
                scanner.getNext();
                i++;
            }
            i--;
        } else if (lineNum == 4) { //int16 4
            for (size_t j = 0; j < 3; j++) {
                EXPECT_TRUE(scanner.nextIs<int16_t>());
                scanner.getNext();
                i++;
            }
            for (size_t j = 0; j < 2; j++) {
                EXPECT_FALSE(scanner.nextIs<int16_t>());
                scanner.getNext();
                i++;
            }
            i--;
        } else if (lineNum == 5) { //uint16 5
            for (size_t j = 0; j < 3; j++) {
                EXPECT_TRUE(scanner.nextIs<uint16_t>());
                scanner.getNext();
                i++;
            }
            for (size_t j = 0; j < 2; j++) {
                EXPECT_FALSE(scanner.nextIs<uint16_t>());
                scanner.getNext();
                i++;
            }
            i--;
        } else if (lineNum == 6) { //int32 6
            for (size_t j = 0; j < 3; j++) {
                EXPECT_TRUE(scanner.nextIs<int32_t>());
                scanner.getNext();
                i++;
            }
            for (size_t j = 0; j < 2; j++) {
                EXPECT_FALSE(scanner.nextIs<int32_t>());
                scanner.getNext();
                i++;
            }
            i--;
        } else if (lineNum == 7) { //uint32 7
            for (size_t j = 0; j < 3; j++) {
                EXPECT_TRUE(scanner.nextIs<uint32_t>());
                scanner.getNext();
                i++;
            }
            for (size_t j = 0; j < 2; j++) {
                EXPECT_FALSE(scanner.nextIs<uint32_t>());
                scanner.getNext();
                i++;
            }
            i--;
        } else if (lineNum == 8) { //int64 8
            for (size_t j = 0; j < 3; j++) {
                EXPECT_TRUE(scanner.nextIs<int64_t>());
                scanner.getNext();
                i++;
            }
            for (size_t j = 0; j < 2; j++) {
                EXPECT_FALSE(scanner.nextIs<int64_t>());
                scanner.getNext();
                i++;
            }
            i--;
        } 
        else if (lineNum == 9) {
            for (size_t j = 0; j < 3; j++) {
                EXPECT_TRUE(scanner.nextIs<uint64_t>());
                scanner.getNext();
                i++;
            }
            for (size_t j = 0; j < 2; j++) {
                EXPECT_FALSE(scanner.nextIs<uint64_t>());
                scanner.getNext();
                i++;
            }
            i--;
        } else if (lineNum == 10) {
            EXPECT_TRUE(scanner.nextIs<float>());
            scanner.getNext();
        } else if (lineNum == 11) {
            EXPECT_TRUE(scanner.nextIs<double>());
            scanner.getNext();
        } else if (lineNum == 12) {
            EXPECT_TRUE(scanner.nextIs<long double>());
            scanner.getNext();
        }
    }
}

TEST(fscanner, getPrevAs) {
    scanpp::fscanner scanner("tests/fscanner/files/values.txt");
    std::ifstream stream("tests/fscanner/files/values.txt");
    std::string str;
    str.resize(scanner.size());
    stream.read(str.data(), scanner.size());
    scanner.seekg(0, std::ios::end);

    size_t numTokens = split(str).size();
    for (size_t i = 0; i < numTokens; i++) {
        size_t lineNum = (numTokens - i) / 5;
        if (lineNum == 0) { //bool 0
            EXPECT_TRUE(scanner.prevIs<bool>());
            EXPECT_TRUE(*scanner.getPrevAs<bool>());
        } else if (lineNum == 1) { //bool 1
            EXPECT_TRUE(scanner.prevIs<bool>());
            EXPECT_FALSE(*scanner.getPrevAs<bool>());
        } else if (lineNum == 2) { //int8 2
            for (size_t j = 0; j < 2; j++) {
                EXPECT_FALSE(scanner.prevIs<int8_t>());
                scanner.getPrev();
                i++;
            }
            for (size_t j = 0; j < 3; j++) {
                EXPECT_TRUE(scanner.prevIs<int8_t>());
                scanner.getPrev();
                i++;
            }
            i--; //to account for the extra i++ at the end of the loop
        } else if (lineNum == 3) { //uint8 3
            for (size_t j = 0; j < 2; j++) {
                EXPECT_FALSE(scanner.prevIs<uint8_t>());
                scanner.getPrev();
                i++;
            }
            for (size_t j = 0; j < 3; j++) {
                EXPECT_TRUE(scanner.prevIs<uint8_t>());
                scanner.getPrev();
                i++;
            }
            i--;
        } else if (lineNum == 4) { //int16 4
            for (size_t j = 0; j < 2; j++) {
                EXPECT_FALSE(scanner.prevIs<int16_t>());
                scanner.getPrev();
                i++;
            }
            for (size_t j = 0; j < 3; j++) {
                EXPECT_TRUE(scanner.prevIs<int16_t>());
                scanner.getPrev();
                i++;
            }
            i--;
        } else if (lineNum == 5) { //uint16 5
            for (size_t j = 0; j < 2; j++) {
                EXPECT_FALSE(scanner.prevIs<uint16_t>());
                scanner.getPrev();
                i++;
            }
            for (size_t j = 0; j < 3; j++) {
                EXPECT_TRUE(scanner.prevIs<uint16_t>());
                scanner.getPrev();
                i++;
            }
            i--;
        } else if (lineNum == 6) { //int32 6
            for (size_t j = 0; j < 2; j++) {
                EXPECT_FALSE(scanner.prevIs<int32_t>());
                scanner.getPrev();
                i++;
            }
            for (size_t j = 0; j < 3; j++) {
                EXPECT_TRUE(scanner.prevIs<int32_t>());
                scanner.getPrev();
                i++;
            }
            i--;
        } else if (lineNum == 7) { //uint32 7
            for (size_t j = 0; j < 2; j++) {
                EXPECT_FALSE(scanner.prevIs<uint32_t>());
                scanner.getPrev();
                i++;
            }
            for (size_t j = 0; j < 3; j++) {
                EXPECT_TRUE(scanner.prevIs<uint32_t>());
                scanner.getPrev();
                i++;
            }
            i--;
        } else if (lineNum == 8) { //int64 8
            for (size_t j = 0; j < 2; j++) {
                EXPECT_FALSE(scanner.prevIs<int64_t>());
                scanner.getPrev();
                i++;
            }
            for (size_t j = 0; j < 3; j++) {
                EXPECT_TRUE(scanner.prevIs<int64_t>());
                scanner.getPrev();
                i++;
            }
            i--;
        } 
        else if (lineNum == 9) {
            for (size_t j = 0; j < 2; j++) {
                EXPECT_FALSE(scanner.prevIs<uint64_t>());
                scanner.getPrev();
                i++;
            }
            for (size_t j = 0; j < 3; j++) {
                EXPECT_TRUE(scanner.prevIs<uint64_t>());
                scanner.getPrev();
                i++;
            }
            i--;
        } else if (lineNum == 10) {
            EXPECT_TRUE(scanner.prevIs<float>());
            scanner.getPrev();
        } else if (lineNum == 11) {
            EXPECT_TRUE(scanner.prevIs<double>());
            scanner.getPrev();
        } else if (lineNum == 12) {
            EXPECT_TRUE(scanner.prevIs<long double>());
            scanner.getPrev();
        }
    }
}