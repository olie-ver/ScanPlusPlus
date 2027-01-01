#include <testpp/testpp.hpp>
#include <iostream>

#include "../../include/scanpp/sscanner.hpp"

TEST(sscanner, getNextByte_Token) {
    std::string str = "Turtle shell";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(scanner.getNextByte(), std::byte{'T'});
    ASSERT_EQ(scanner.getNextByte(), std::byte{'u'});
    ASSERT_EQ(scanner.getNextByte(), std::byte{'r'});
    ASSERT_EQ(scanner.getNextByte(), std::byte{'t'});
    ASSERT_EQ(scanner.getNextByte(), std::byte{'l'});
    ASSERT_EQ(scanner.getNextByte(), std::byte{'e'});
    ASSERT_EQ(scanner.getNext(), "shell");

    scanner.seekg(0, std::ios::beg);

    ASSERT_EQ(scanner.getNextByte(), std::byte{'T'});
    ASSERT_EQ(scanner.getNext(), "Turtle");
    scanner.seekg(4, std::ios::beg);
    ASSERT_EQ(scanner.getNextByte(), std::byte{'l'});
    ASSERT_EQ(scanner.getNext(), "Turtle");

    ASSERT_EQ(scanner.tellg(), 6);

    ASSERT_EQ(scanner.getNextByte(), std::byte{' '});
    ASSERT_EQ(scanner.getNextByte(), std::byte{'s'});
    ASSERT_EQ(scanner.getNext(), "shell");
}

TEST(sscanner, getPrevByte_Token) {
    std::string str = "Turtle shell";
    scanpp::sscanner scanner(str);

    scanner.seekg(0, std::ios::end);

    ASSERT_EQ(scanner.getPrevByte(), std::byte{'l'});
    ASSERT_EQ(scanner.getPrevByte(), std::byte{'l'});
    ASSERT_EQ(scanner.getPrevByte(), std::byte{'e'});
    ASSERT_EQ(scanner.getPrevByte(), std::byte{'h'});
    ASSERT_EQ(scanner.getPrevByte(), std::byte{'s'});
    EXPECT_EQ(scanner.getPrev(), "Turtle");

    scanner.seekg(0, std::ios::end);

    ASSERT_EQ(scanner.getPrevByte(), std::byte{'l'});
    ASSERT_EQ(scanner.getPrev(), "shell");
    scanner.seekg(-3, std::ios::end);
    ASSERT_EQ(scanner.getPrevByte(), std::byte{'h'});
    ASSERT_EQ(scanner.getPrev(), "shell");

    ASSERT_EQ(scanner.getPrevByte(), std::byte{' '});

    ASSERT_EQ(scanner.tellg(), 6);

    ASSERT_EQ(scanner.getPrevByte(), std::byte{'e'});
    ASSERT_EQ(scanner.getPrevByte(), std::byte{'l'});
    ASSERT_EQ(scanner.getPrev(), "Turtle");
}

TEST(sscanner, mixByte_Token) {
    std::string str = "My Little Pony";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(scanner.getNext(), "My");
    ASSERT_EQ(scanner.getNextByte(), std::byte{' '});
    ASSERT_EQ(scanner.getPrev(), "My");
    ASSERT_EQ(scanner.getNext(), "Little");
    ASSERT_EQ(scanner.getNextByte(), std::byte{' '});
    ASSERT_EQ(scanner.getNextByte(), std::byte{'P'});
    ASSERT_EQ(scanner.getNextByte(), std::byte{'o'});
    ASSERT_EQ(scanner.getNextByte(), std::byte{'n'});
    ASSERT_EQ(scanner.getNext(), "Pony");
    ASSERT_EQ(scanner.getPrev(), "Little");

    scanner.seekg(0, std::ios::end);
    ASSERT_EQ(scanner.getPrev(), "Pony");
    ASSERT_EQ(scanner.getPrevByte(), std::byte{' '});
    ASSERT_EQ(scanner.getPrevByte(), std::byte{'e'});
    ASSERT_EQ(scanner.getPrevByte(), std::byte{'l'});
    ASSERT_EQ(scanner.getPrevByte(), std::byte{'t'});
    ASSERT_EQ(scanner.getPrevByte(), std::byte{'t'});
    ASSERT_EQ(scanner.getNext(), "Little");
    ASSERT_EQ(scanner.getPrevByte(), std::byte{' '});
    ASSERT_EQ(scanner.getPrev(), "My");
    ASSERT_EQ(scanner.getNextByte(), std::byte{' '});

    ASSERT_EQ(scanner.getNext(), "Little");
    ASSERT_EQ(scanner.getNextByte(), std::byte{' '});
    
    scanner.seekg(5);
    ASSERT_EQ(scanner.getNext(), "Little");
    ASSERT_EQ(scanner.getPrevByte(), std::byte{' '});

    scanner.seekg(5);
    ASSERT_EQ(scanner.getPrev(), "Little");
    ASSERT_EQ(scanner.getPrevByte(), std::byte{' '});

    scanner.seekg(5);
    ASSERT_EQ(scanner.getPrev(), "Little");
    ASSERT_EQ(scanner.getNextByte(), std::byte{' '});
}