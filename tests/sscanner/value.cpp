#include <testpp/testpp.hpp>
#include <iostream>

#include "../../include/scanpp/sscanner.hpp"

TEST(sscanner, getNextAs) {
    std::string str = "t F True What";
    scanpp::sscanner scanner(str);

    EXPECT_TRUE(scanner.nextIs<bool>());
    EXPECT_TRUE(*scanner.getNextAs<bool>());
    EXPECT_TRUE(scanner.nextIs<bool>());
    EXPECT_FALSE(*scanner.getNextAs<bool>());

    str = "-1 23 4356";
    scanner.swap(str);

    EXPECT_TRUE(scanner.nextIs<int>());
    EXPECT_FALSE(scanner.nextIs<unsigned int>());
    EXPECT_EQ(scanner.getNextAs<int>(), -1);
    EXPECT_EQ(scanner.getNextAs<int>(), 23);
    EXPECT_EQ(scanner.getNextAs<int>(), 4356);

    EXPECT_EQ(scanner.getPrev(), "23");
}

TEST(sscanner, getPrevAs) {
    std::string str = "t F True What";
    scanpp::sscanner scanner(str);
    scanner.seekg(0, std::ios::end);

    EXPECT_FALSE(scanner.prevIs<bool>());
    EXPECT_EQ(scanner.getPrevAs<bool>(), std::nullopt);
    EXPECT_TRUE(scanner.prevIs<bool>());
    EXPECT_TRUE(*scanner.getPrevAs<bool>());

    str = "-1 23 4356";
    scanner.swap(str);
    scanner.seekg(0, std::ios::end);

    EXPECT_TRUE(scanner.prevIs<int>());
    EXPECT_EQ(scanner.getPrevAs<int>(), 4356);
    EXPECT_EQ(scanner.getPrevAs<int>(), 23);
    EXPECT_FALSE(scanner.prevIs<unsigned int>());
    EXPECT_EQ(scanner.getPrevAs<int>(), -1);
    EXPECT_EQ(scanner.getPrevAs<int>(), std::nullopt);

    EXPECT_EQ(scanner.getNext(), "-1");
}