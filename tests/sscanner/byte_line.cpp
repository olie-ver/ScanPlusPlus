#include <testpp/testpp.hpp>
#include <iostream>

#include "../../include/scanpp/sscanner.hpp"

TEST(sscanner, getNextByte_Line) {
    std::string str = "Mameemamow\r\n";
    scanpp::sscanner scanner(str);

    EXPECT_EQ(scanner.getNextLine(), "Mameemamow");
    EXPECT_EQ(scanner.getNextByte(), std::byte{0});

    str = "Line1\nLine2\r\n";
    scanner.swap(str);

    EXPECT_EQ(scanner.getNextLine(), "Line1");
    EXPECT_EQ(scanner.getNextByte(), std::byte{'L'});
    EXPECT_EQ(scanner.getNextLine(), "Line2");
    EXPECT_EQ(scanner.getPrevByte(), std::byte{'\n'});
}

TEST(sscanner, getPrevByte_Line) {
    std::string str = "\r\nMameemamow\r\n";
    scanpp::sscanner scanner(str);

    scanner.seekg(0, std::ios::end);
    EXPECT_EQ(scanner.getPrevLine(), "Mameemamow");
    EXPECT_EQ(scanner.getPrevByte(), std::byte{'\n'});

    str = "Line1\nLine2\r\nLine3\n";
    scanner.swap(str);
    scanner.seekg(0, std::ios::end);
    EXPECT_EQ(scanner.getPrevLine(), "Line3");
    EXPECT_EQ(scanner.getPrevLine(), "Line2");
    EXPECT_EQ(scanner.getNextByte(), std::byte{'L'});
    scanner.seekg(0, std::ios::end);
    EXPECT_EQ(scanner.getPrevLine(), "Line3");
    EXPECT_EQ(scanner.getPrevLine(), "Line2");
    EXPECT_EQ(scanner.getPrevByte(), std::byte{'\n'});
}