#include <testpp/testpp.hpp>

#include "../../include/sscanner.hpp"
#include <iostream>

TEST(sscanner, seekg) {
    std::string str = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Integer egestas.";
    std::cout << str.size() << std::endl;
    scanpp::sscanner scanner(str);

    scanner.seekg(5, std::ios::beg);
    ASSERT_EQ(scanner.tellg(), 5);

    scanner.seekg(1000, std::ios::beg);
    ASSERT_EQ(scanner.tellg(), scanner.size());

    scanner.seekg(-100, std::ios::beg);
    ASSERT_EQ(scanner.tellg(), 0);
}

TEST(sscanner, getsWholeTokenWhenSeekedInMiddle) {
    std::string str(50, 'A');
    scanpp::sscanner scanner(str);
    scanner.seekg(20, std::ios::beg);

    ASSERT_EQ(scanner.getFirst(), str);
    ASSERT_EQ(scanner.getLast(), str);

    scanpp::sscanner scanner2(str);
    scanner2.seekg(20, std::ios::beg);

    ASSERT_EQ(scanner2.getNext(), str);

    scanpp::sscanner scanner3(str);
    scanner3.seekg(20, std::ios::beg);
    ASSERT_EQ(scanner3.getPrev(), str);
}

TEST(sscanner, getsCorrectTokenWhenSeekedToBoundary_StartNext) {
    std::string str = "hello world";
    size_t pos = str.find(" ");
    scanpp::sscanner scanner(str);

    scanner.seekg(pos, std::ios::beg);
    ASSERT_EQ(scanner.getNext(), "world");

    scanner.seekg(pos, std::ios::beg);
    ASSERT_EQ(scanner.getPrev(), "hello");

    scanner.seekg(pos + 1, std::ios::beg);
    ASSERT_EQ(scanner.getNextByte(), std::byte{'w'});

    scanner.seekg(pos + 1, std::ios::beg);
    ASSERT_EQ(scanner.getPrevByte(), std::byte{'o'});
}

TEST(sscanner, getsCorrectTokenWhenSeekedToBoundary_StartPrev) {
    std::string str = "hello world";
    size_t pos = str.find(" ");
    scanpp::sscanner scanner(str);

    scanner.seekg(pos, std::ios::beg);
    ASSERT_EQ(scanner.getPrev(), "hello");

    scanner.seekg(pos, std::ios::beg);
    ASSERT_EQ(scanner.getNext(), "world");

    scanner.seekg(pos + 1, std::ios::beg);
    ASSERT_EQ(scanner.getPrevByte(), std::byte{'o'});

    scanner.seekg(pos + 1, std::ios::beg);
    ASSERT_EQ(scanner.getNextByte(), std::byte{'w'});
}