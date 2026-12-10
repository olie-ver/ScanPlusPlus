#include <testpp/testpp.hpp>
#include "../../include/sscanner.hpp"
#include <iostream>

TEST(sscanner, getNextByte) {
    std::string str = "Hi there";
    scanpp::sscanner scanner(str);

    for (size_t i = 0; i < str.size(); i++) {
        // std::cout << str[i] << std::endl;
        ASSERT_EQ(scanner.getNextByte(), std::byte(static_cast<unsigned char>(str[i])));
    }

    ASSERT_EQ(scanner.getNextByte(), std::nullopt);
}

TEST(sscanner, getPrevByte) {
    std::string str = "Hi there";
    scanpp::sscanner scanner(str);

    scanner.seekg(0, std::ios::end);

    std::reverse(str.begin(), str.end());

    for (size_t i = 0; i < str.size(); i++) {
        // std::cout << str[i] << std::endl;
        ASSERT_EQ(scanner.getPrevByte(), std::byte(static_cast<unsigned char>(str[i])));
    }

    ASSERT_EQ(scanner.getPrevByte(), std::nullopt);
}

TEST(sscanner, getByteMix) {
    std::string str = "Hi there";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(scanner.getNextByte(), std::byte{'H'});
    ASSERT_EQ(scanner.getNextByte(), std::byte{'i'});
    ASSERT_EQ(scanner.getPrevByte(), std::byte{'H'});
    ASSERT_EQ(scanner.getNextByte(), std::byte{'i'});
    ASSERT_EQ(scanner.getNextByte(), std::byte{' '});
    ASSERT_EQ(scanner.getNextByte(), std::byte{'t'});
    ASSERT_EQ(scanner.getNextByte(), std::byte{'h'});
    ASSERT_EQ(scanner.getPrevByte(), std::byte{'t'});
    ASSERT_EQ(scanner.getPrevByte(), std::byte{' '});
}

TEST(sscanner, mixGetNextByte_GetNext) {
    std::string str = "What's up?";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(scanner.getNext(), "What's");
    ASSERT_EQ(scanner.getNextByte(), std::byte{' '});
    ASSERT_EQ(scanner.getNext(), "up?");

    scanner.seekg(0);
    ASSERT_EQ(scanner.getNextByte(), std::byte{'W'});
    ASSERT_EQ(scanner.getNextByte(), std::byte{'h'});
    ASSERT_EQ(scanner.getNextByte(), std::byte{'a'});
    ASSERT_EQ(scanner.getNextByte(), std::byte{'t'});
    ASSERT_EQ(scanner.getNextByte(), std::byte{'\''});
    ASSERT_EQ(scanner.getNextByte(), std::byte{'s'});
    ASSERT_EQ(scanner.getNext(), "up?"); //Because the scanner is now pointed at the space in between the words
}

TEST(sscanner, mixGetPrevByte_GetPrev) {
    std::string str = "What's up?";
    scanpp::sscanner scanner(str);

    scanner.seekg(0, std::ios::end);
    ASSERT_EQ(scanner.getPrevByte(), std::byte{'?'});
    ASSERT_EQ(scanner.getPrevByte(), std::byte{'p'});
    ASSERT_EQ(scanner.getPrevByte(), std::byte{'u'});
    ASSERT_EQ(scanner.getPrev(), "What's"); //Because the scanner is now pointed at the space in between the words

    scanner.seekg(0, std::ios::end);
    ASSERT_EQ(scanner.getPrevByte(), std::byte{'?'});
    ASSERT_EQ(scanner.getPrev(), "up?");

    scanner.seekg(0, std::ios::end);
    ASSERT_EQ(scanner.getPrev(), "up?");
    ASSERT_EQ(scanner.getPrevByte(), std::byte{' '});
}

TEST(sscanner, mixGetByte_GetToken) {
    std::string str = "What's up?";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(scanner.getNext(), "What's");
    ASSERT_EQ(scanner.getNextByte(), std::byte{' '});
    ASSERT_EQ(scanner.getPrev(), "What's");
    ASSERT_EQ(scanner.getNextByte(), std::byte{' '});
    ASSERT_EQ(scanner.getNextByte(), std::byte{'u'});
    ASSERT_EQ(scanner.getNext(), "up?");
    ASSERT_EQ(scanner.getPrevByte(), std::byte{' '});
    std::cout << "IMPORTANT" << std::endl;
    ASSERT_EQ(scanner.getNextByte(), std::byte{'u'}); 
    std::cout << "END OF IMPORTANT" << std::endl;
    EXPECT_EQ(scanner.getPrev(), "up?"); //Is actually "What's"
}
