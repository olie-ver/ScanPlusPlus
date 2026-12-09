#include <testpp/testpp.hpp>

#include "../../include/sscanner.hpp"
#include <iostream>

TEST(sscanner, getNextByte) {
    std::string str = "Hi hi";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(*scanner.getNextByte(), std::byte{'H'});
    ASSERT_EQ(*scanner.getNextByte(), std::byte{'i'});
    ASSERT_EQ(*scanner.getNextByte(), std::byte{' '});
    ASSERT_EQ(*scanner.getNextByte(), std::byte{'h'});
    ASSERT_EQ(*scanner.getNextByte(), std::byte{'i'});
    ASSERT_EQ(scanner.getNextByte(), std::nullopt);

    scanner.seekg(0, std::ios::beg);

    ASSERT_EQ(*scanner.getNextByte(), std::byte{'H'});
    EXPECT_EQ(scanner.getNext(), "Hi");
    ASSERT_EQ(scanner.getNextByte(), std::byte{' '});
    ASSERT_EQ(scanner.getNextByte(), std::byte{'h'});
    ASSERT_EQ(scanner.getNext(), "hi");

    ASSERT_EQ(*scanner.getPrevByte(), std::byte{'i'});
    ASSERT_EQ(*scanner.getPrevByte(), std::byte{'h'});
    ASSERT_EQ(*scanner.getPrevByte(), std::byte{' '});
    ASSERT_EQ(*scanner.getPrevByte(), std::byte{'i'});
    ASSERT_EQ(*scanner.getPrevByte(), std::byte{'H'});
    ASSERT_EQ(scanner.getPrevByte(), std::nullopt);

    ASSERT_EQ(scanner.getNext(), "Hi");
    ASSERT_EQ(scanner.getNext(), "hi");
    ASSERT_EQ(scanner.getNext(), "");

    ASSERT_EQ(scanner.getPrev(), "hi");
    ASSERT_EQ(scanner.getPrevByte(), std::byte{' '});
    ASSERT_EQ(scanner.getPrev(), "Hi");

    scanner.getNextByte();
    ASSERT_EQ(scanner.getPrev(), "Hi");
    scanner.getNextByte();
    scanner.getNextByte();
    ASSERT_EQ(scanner.getPrev(), "Hi");

    std::byte f = *scanner.getNextByte();
    std::byte c = *scanner.getNextByte();

    ASSERT_EQ(*scanner.getPrevByte(), c);
    ASSERT_EQ(*scanner.getPrevByte(), f);
}

TEST(sscanner, getBool) {
    // std::cout << "GETBOOLSTART" << std::endl;
    std::string str = "1 0 tRuE fAlsE T F 9 .";
    scanpp::sscanner scanner(str);

    ASSERT_TRUE(*scanner.getNextAs<bool>()); //1
    // std::optional<bool> ye = scanner.getNextAs<bool>();
    // std::cout << *ye << std::endl;
    ASSERT_FALSE(*scanner.getNextAs<bool>()); //0
    ASSERT_TRUE(*scanner.getNextAs<bool>()); //tRuE
    ASSERT_FALSE(*scanner.getNextAs<bool>()); //fAlsE
    ASSERT_TRUE(*scanner.getNextAs<bool>()); //T
    ASSERT_FALSE(*scanner.getNextAs<bool>()); //F
    ASSERT_TRUE(*scanner.getNextAs<bool>()); //9

    scanner.getLast();
    ASSERT_TRUE(*scanner.getPrevAs<bool>()); //9
    ASSERT_FALSE(*scanner.getPrevAs<bool>()); //F
    ASSERT_TRUE(*scanner.getPrevAs<bool>()); //T
    ASSERT_FALSE(*scanner.getPrevAs<bool>()); //fAlsE
    ASSERT_TRUE(*scanner.getPrevAs<bool>()); //tRuE
    ASSERT_FALSE(*scanner.getPrevAs<bool>()); //0
    ASSERT_TRUE(*scanner.getPrevAs<bool>()); //1
}

TEST(sscanner, getShort) {
    std::string str = "100 -99999 99999 3000";
    scanpp::sscanner scanner(str);

    ASSERT_TRUE(scanner.nextIs<short>()); //100
    ASSERT_EQ(*scanner.getNextAs<short>(), 100);
    ASSERT_FALSE(scanner.nextIs<short>()); //-99999
    ASSERT_EQ(scanner.getNextAs<short>(), std::nullopt);
    ASSERT_FALSE(scanner.nextIs<short>()); //9999
    ASSERT_EQ(scanner.getNextAs<short>(), std::nullopt);
    ASSERT_TRUE(scanner.nextIs<short>()); //3000
    ASSERT_EQ(*scanner.getNextAs<short>(), 3000);

    std::string str2 = "100 -99999 99999 3000 .";
    scanner.swap(str2);

    scanner.getLast();
    ASSERT_TRUE(scanner.prevIs<short>());
    ASSERT_EQ(*scanner.getPrevAs<short>(), 3000);
    scanner.prevIs<short>();
    ASSERT_EQ(scanner.getPrevAs<short>(), std::nullopt);
    scanner.prevIs<short>();
    ASSERT_EQ(scanner.getPrevAs<short>(), std::nullopt);
    ASSERT_EQ(*scanner.getPrevAs<short>(), 100);
}

TEST(sscanner, getUShort) {
    std::string str = "100 -99999 9999 -3000";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(*scanner.getNextAs<unsigned short>(), 100);
    ASSERT_EQ(scanner.getNextAs<unsigned short>(), std::nullopt);
    ASSERT_EQ(*scanner.getNextAs<unsigned short>(), 9999);
    ASSERT_EQ(scanner.getNextAs<unsigned short>(), std::nullopt);
    ASSERT_EQ(scanner.getNextAs<unsigned short>(), std::nullopt);

    std::string str2 = "100 -99999 9999 -3000 .";
    scanner.swap(str2);

    scanner.getLast();
    ASSERT_EQ(scanner.getPrevAs<unsigned short>(), std::nullopt);
    ASSERT_EQ(*scanner.getPrevAs<unsigned short>(), 9999);
    ASSERT_EQ(scanner.getPrevAs<unsigned short>(), std::nullopt);
    ASSERT_EQ(*scanner.getPrevAs<unsigned short>(), 100);
    ASSERT_EQ(scanner.getPrevAs<unsigned short>(), std::nullopt);
}

TEST(sscanner, getInt) {
    std::string str = "100 99999 -99999 99999999999 .";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(*scanner.getNextAs<int>(), 100);
    ASSERT_EQ(*scanner.getNextAs<int>(), 99999);
    ASSERT_EQ(*scanner.getNextAs<int>(), -99999);
    ASSERT_EQ(scanner.getNextAs<int>(), std::nullopt);
    ASSERT_EQ(scanner.getNextAs<int>(), std::nullopt);

    scanner.getLast();
    ASSERT_EQ(scanner.getPrevAs<int>(), std::nullopt);
    ASSERT_EQ(*scanner.getPrevAs<int>(), -99999);
    ASSERT_EQ(*scanner.getPrevAs<int>(), 99999);
    ASSERT_EQ(*scanner.getPrevAs<int>(), 100);
    ASSERT_EQ(scanner.getPrevAs<int>(), std::nullopt);
}

TEST(sscanner, getUInt) {
    std::string str = "100 99999 -99999 99999999999 .";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(*scanner.getNextAs<unsigned int>(), 100);
    ASSERT_EQ(*scanner.getNextAs<unsigned int>(), 99999);
    ASSERT_EQ(scanner.getNextAs<unsigned int>(), std::nullopt);
    ASSERT_EQ(scanner.getNextAs<unsigned int>(), std::nullopt);
    ASSERT_EQ(scanner.getNextAs<unsigned int>(), std::nullopt);

    scanner.getLast();
    ASSERT_EQ(scanner.getPrevAs<unsigned int>(), std::nullopt);
    ASSERT_EQ(scanner.getPrevAs<unsigned int>(), std::nullopt);
    ASSERT_EQ(*scanner.getPrevAs<unsigned int>(), 99999);
    ASSERT_EQ(*scanner.getPrevAs<unsigned int>(), 100);
    ASSERT_EQ(scanner.getPrevAs<unsigned int>(), std::nullopt);
}

TEST(sscanner, getLong) {
    std::string str = "100 99999 -99999 99999999999 .";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(*scanner.getNextAs<long>(), 100);
    ASSERT_EQ(*scanner.getNextAs<long>(), 99999);
    ASSERT_EQ(*scanner.getNextAs<long>(), -99999);
    ASSERT_EQ(*scanner.getNextAs<long>(), 99999999999);
    ASSERT_EQ(scanner.getNextAs<long>(), std::nullopt);

    scanner.getLast();
    ASSERT_EQ(*scanner.getPrevAs<long>(), 99999999999);
    ASSERT_EQ(*scanner.getPrevAs<long>(), -99999);
    ASSERT_EQ(*scanner.getPrevAs<long>(), 99999);
    ASSERT_EQ(*scanner.getPrevAs<long>(), 100);
    ASSERT_EQ(scanner.getPrevAs<long>(), std::nullopt);
}

TEST(sscanner, getULong) {
    std::string str = "100 99999 -99999 99999999999 .";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(*scanner.getNextAs<unsigned long>(), 100);
    ASSERT_EQ(*scanner.getNextAs<unsigned long>(), 99999);
    ASSERT_EQ(scanner.getNextAs<unsigned long>(), std::nullopt);
    ASSERT_EQ(*scanner.getNextAs<unsigned long>(), 99999999999);
    ASSERT_EQ(scanner.getNextAs<unsigned long>(), std::nullopt);

    scanner.getLast();
    ASSERT_EQ(*scanner.getPrevAs<unsigned long>(), 99999999999);
    ASSERT_EQ(scanner.getPrevAs<unsigned long>(), std::nullopt);
    ASSERT_EQ(*scanner.getPrevAs<unsigned long>(), 99999);
    ASSERT_EQ(*scanner.getPrevAs<unsigned long>(), 100);
    ASSERT_EQ(scanner.getPrevAs<unsigned long>(), std::nullopt);
}

TEST(sscanner, getLongLong) {
    std::string str = "100 99999 -99999 99999999999 .";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(*scanner.getNextAs<long long>(), 100);
    ASSERT_EQ(*scanner.getNextAs<long long>(), 99999);
    ASSERT_EQ(*scanner.getNextAs<long long>(), -99999);
    ASSERT_EQ(*scanner.getNextAs<long long>(), 99999999999);
    ASSERT_EQ(scanner.getNextAs<long long>(), std::nullopt);

    scanner.getLast();
    ASSERT_EQ(*scanner.getPrevAs<long long>(), 99999999999);
    ASSERT_EQ(*scanner.getPrevAs<long long>(), -99999);
    ASSERT_EQ(*scanner.getPrevAs<long long>(), 99999);
    ASSERT_EQ(*scanner.getPrevAs<long long>(), 100);
    ASSERT_EQ(scanner.getPrevAs<long long>(), std::nullopt);
}

TEST(sscanner, getULongLong) {
    std::string str = "100 99999 -99999 99999999999 .";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(*scanner.getNextAs<unsigned long long>(), 100);
    ASSERT_EQ(*scanner.getNextAs<unsigned long long>(), 99999);
    ASSERT_EQ(scanner.getNextAs<unsigned long long>(), std::nullopt);
    ASSERT_EQ(*scanner.getNextAs<unsigned long long>(), 99999999999);
    ASSERT_EQ(scanner.getNextAs<unsigned long long>(), std::nullopt);

    scanner.getLast();
    ASSERT_EQ(*scanner.getPrevAs<unsigned long long>(), 99999999999);
    ASSERT_EQ(scanner.getPrevAs<unsigned long long>(), std::nullopt);
    ASSERT_EQ(*scanner.getPrevAs<unsigned long long>(), 99999);
    ASSERT_EQ(*scanner.getPrevAs<unsigned long long>(), 100);
    ASSERT_EQ(scanner.getPrevAs<unsigned long long>(), std::nullopt);
}

TEST(sscanner, getFloat) {
    std::string str = "242345.21961549 428033.0844777 347411.93464539 484705.88404289 922876.81742749 .";
    scanpp::sscanner scanner(str);

    ASSERT_REL_NEAR(*scanner.getNextAs<float>(), 242345.21961549, 0.000001);
    ASSERT_REL_NEAR(*scanner.getNextAs<float>(), 428033.0844777, 0.000001);
    ASSERT_REL_NEAR(*scanner.getNextAs<float>(), 347411.93464539, 0.000001);
    ASSERT_REL_NEAR(*scanner.getNextAs<float>(), 484705.88404289, 0.000001);
    ASSERT_REL_NEAR(*scanner.getNextAs<float>(), 922876.81742749, 0.000001);

    scanner.getLast();
    ASSERT_REL_NEAR(*scanner.getPrevAs<float>(), 922876.81742749, 0.000001);
    ASSERT_REL_NEAR(*scanner.getPrevAs<float>(), 484705.88404289, 0.000001);
    ASSERT_REL_NEAR(*scanner.getPrevAs<float>(), 347411.93464539, 0.000001);
    ASSERT_REL_NEAR(*scanner.getPrevAs<float>(), 428033.0844777, 0.000001);
    ASSERT_REL_NEAR(*scanner.getPrevAs<float>(), 242345.21961549, 0.000001);
}

TEST(sscanner, getDouble) {
    std::string str = "242345.21961549 428033.0844777 347411.93464539 484705.88404289 922876.81742749 .";
    scanpp::sscanner scanner(str);

    ASSERT_REL_NEAR(*scanner.getNextAs<double>(), 242345.21961549, 0.000001);
    ASSERT_REL_NEAR(*scanner.getNextAs<double>(), 428033.0844777, 0.000001);
    ASSERT_REL_NEAR(*scanner.getNextAs<double>(), 347411.93464539, 0.000001);
    ASSERT_REL_NEAR(*scanner.getNextAs<double>(), 484705.88404289, 0.000001);
    ASSERT_REL_NEAR(*scanner.getNextAs<double>(), 922876.81742749, 0.000001);

    scanner.getLast();
    ASSERT_REL_NEAR(*scanner.getPrevAs<double>(), 922876.81742749, 0.000001);
    ASSERT_REL_NEAR(*scanner.getPrevAs<double>(), 484705.88404289, 0.000001);
    ASSERT_REL_NEAR(*scanner.getPrevAs<double>(), 347411.93464539, 0.000001);
    ASSERT_REL_NEAR(*scanner.getPrevAs<double>(), 428033.0844777, 0.000001);
    ASSERT_REL_NEAR(*scanner.getPrevAs<double>(), 242345.21961549, 0.000001);
}

TEST(sscanner, getLongDouble) {
    std::string str = "242345.21961549 428033.0844777 347411.93464539 484705.88404289 922876.81742749 .";
    scanpp::sscanner scanner(str);

    ASSERT_REL_NEAR(*scanner.getNextAs<long double>(), 242345.21961549, 0.000001);
    ASSERT_REL_NEAR(*scanner.getNextAs<long double>(), 428033.0844777, 0.000001);
    ASSERT_REL_NEAR(*scanner.getNextAs<long double>(), 347411.93464539, 0.000001);
    ASSERT_REL_NEAR(*scanner.getNextAs<long double>(), 484705.88404289, 0.000001);
    ASSERT_REL_NEAR(*scanner.getNextAs<long double>(), 922876.81742749, 0.000001);

    scanner.getLast();
    ASSERT_REL_NEAR(*scanner.getPrevAs<long double>(), 922876.81742749, 0.000001);
    ASSERT_REL_NEAR(*scanner.getPrevAs<long double>(), 484705.88404289, 0.000001);
    ASSERT_REL_NEAR(*scanner.getPrevAs<long double>(), 347411.93464539, 0.000001);
    ASSERT_REL_NEAR(*scanner.getPrevAs<long double>(), 428033.0844777, 0.000001);
    ASSERT_REL_NEAR(*scanner.getPrevAs<long double>(), 242345.21961549, 0.000001);
}