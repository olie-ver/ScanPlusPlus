#include <testpp/testpp.hpp>

#include "../../include/sscanner.hpp"

TEST(sscanner, hasNextChar) {
    std::string str = "hi there";
    scanpp::sscanner scanner(str);

    ASSERT_TRUE(scanner.hasNextChar());
    scanner.seekg(str.size() - 1);
    ASSERT_FALSE(scanner.hasNextChar());
} 

TEST(sscanner, hasNextUChar) {
    std::string str = "hi there";
    scanpp::sscanner scanner(str);

    ASSERT_TRUE(scanner.hasNextUChar());
    scanner.seekg(str.size());
    ASSERT_FALSE(scanner.hasNextUChar());
}

TEST(sscanner, hasNextBool) {
    std::string str = "TRUE TrUe FALSE fAlSe T F 0 1 what's up 001";
    scanpp::sscanner scanner(str);

    ASSERT_TRUE(scanner.nextIs<bool>());
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<bool>());
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<bool>());
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<bool>());
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<bool>());
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<bool>());
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<bool>());
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<bool>());
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<bool>());
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<bool>());
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<bool>());
}

TEST(sscanner, hasNextShort) {
    std::string str = "123 not-a-number hi100 h00p 100p -100 0x15 015 0b100 9147483647 -9147483647";
    scanpp::sscanner scanner(str);

    ASSERT_TRUE(scanner.nextIs<short>()); //123
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<short>()); //not-a-number
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<short>()); //hi100
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<short>()); //h00p
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<short>()); //100p
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<short>()); //-100
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<short>()); //0x15
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<short>()); //015
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<short>()); //0b100 => we will not support the binary prefix unless people REALLY want it
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<short>()); //9147483647
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<short>()); //-9147483647
}

TEST(sscanner, hasNextUShort) {
    std::string str = "123 not-a-number hi100 h00p 100p -100 0x15 015 0b100 9147483647 -9147483647";
    scanpp::sscanner scanner(str);

    ASSERT_TRUE(scanner.nextIs<unsigned short>()); //123
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<unsigned short>()); //not-a-number
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<unsigned short>()); //hi100
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<unsigned short>()); //h00p
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<unsigned short>()); //100p
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<unsigned short>()); //-100
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<unsigned short>()); //0x15
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<unsigned short>()); //015
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<unsigned short>()); //0b100 => we will not support the binary prefix unless people REALLY want it
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<unsigned short>()); //9147483647
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<unsigned short>()); //-9147483647
}

TEST(sscanner, hasNextInt) {
    std::string str = "123 not-a-number hi100 h00p 100p -100 0x15 015 0b100 9147483647";
    scanpp::sscanner scanner(str);

    ASSERT_TRUE(scanner.nextIs<int>()); //123
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<int>()); //not-a-number
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<int>()); //hi100
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<int>()); //h00p
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<int>()); //100p
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<int>()); //-100
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<int>()); //0x15
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<int>()); //015
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<int>()); //0b100 => we will not support the binary prefix unless people REALLY want it
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<int>()); //9147483647
}

TEST(sscanner, hasNextUInt) {
    std::string str = "123 not-a-number hi100 h00p 100p -100 0x15 015 0b100 9147483647";
    scanpp::sscanner scanner(str);

    ASSERT_TRUE(scanner.nextIs<unsigned int>()); //123
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<unsigned int>()); //not-a-number
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<unsigned int>()); //hi100
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<unsigned int>()); //h00p
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<unsigned int>()); //100p
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<unsigned int>()); //-100
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<unsigned int>()); //0x15
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<unsigned int>()); //015
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<unsigned int>()); //0b100 => we will not support the binary prefix unless people REALLY want it
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<unsigned int>()); //9147483647
}

TEST(sscanner, hasNextLong) {
    std::string str = "123 not-a-number hi100 h00p 100p -100 0x15 015 0b100 9147483647";
    scanpp::sscanner scanner(str);

    ASSERT_TRUE(scanner.nextIs<long>()); //123
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<long>()); //not-a-number
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<long>()); //hi100
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<long>()); //h00p
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<long>()); //100p
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<long>()); //-100
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<long>()); //0x15
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<long>()); //015
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<long>()); //0b100 => we will not support the binary prefix unless people REALLY want it
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<long>()); //9147483647
}

TEST(sscanner, hasNextULong) {
    std::string str = "123 not-a-number hi100 h00p 100p -100 0x15 015 0b100 9147483647";
    scanpp::sscanner scanner(str);

    ASSERT_TRUE(scanner.nextIs<unsigned long>()); //123
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<unsigned long>()); //not-a-number
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<unsigned long>()); //hi100
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<unsigned long>()); //h00p
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<unsigned long>()); //100p
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<unsigned long>()); //-100
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<unsigned long>()); //0x15
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<unsigned long>()); //015
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<unsigned long>()); //0b100 => we will not support the binary prefix unless people REALLY want it
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<unsigned long>()); //9147483647
}

TEST(sscanner, hasNextLongLong) {
    std::string str = "123 not-a-number hi100 h00p 100p -100 0x15 015 0b100 9147483647";
    scanpp::sscanner scanner(str);

    ASSERT_TRUE(scanner.nextIs<long long>()); //123
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<long long>()); //not-a-number
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<long long>()); //hi100
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<long long>()); //h00p
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<long long>()); //100p
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<long long>()); //-100
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<long long>()); //0x15
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<long long>()); //015
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<long long>()); //0b100 => we will not support the binary prefix unless people REALLY want it
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<long long>()); //9147483647
}

TEST(sscanner, hasNextULongLong) {
    std::string str = "123 not-a-number hi100 h00p 100p -100 0x15 015 0b100 9147483647";
    scanpp::sscanner scanner(str);

    ASSERT_TRUE(scanner.nextIs<unsigned long long>()); //123
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<unsigned long long>()); //not-a-number
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<unsigned long long>()); //hi100
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<unsigned long long>()); //h00p
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<unsigned long long>()); //100p
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<unsigned long long>()); //-100
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<unsigned long long>()); //0x15
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<unsigned long long>()); //015
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<unsigned long long>()); //0b100 => we will not support the binary prefix unless people REALLY want it
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<unsigned long long>()); //9147483647
}

TEST(sscanner, hasNextFloat) {
    std::string str = "123 not-a-number hi100 h00p 100p -100 0x15 015 0b100 9147483647 0.111";
    scanpp::sscanner scanner(str);

    ASSERT_TRUE(scanner.nextIs<float>()); //123
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<float>()); //not-a-number
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<float>()); //hi100
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<float>()); //h00p
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<float>()); //100p
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<float>()); //-100
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<float>()); //0x15
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<float>()); //015
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<float>()); //0b100 => we will not support the binary prefix unless people REALLY want it
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<float>()); //9147483647
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<float>()); //0.111
}

TEST(sscanner, hasNextDouble) {
    std::string str = "123 not-a-number hi100 h00p 100p -100 0x15 015 0b100 9147483647 0.111";
    scanpp::sscanner scanner(str);

    ASSERT_TRUE(scanner.nextIs<double>()); //123
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<double>()); //not-a-number
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<double>()); //hi100
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<double>()); //h00p
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<double>()); //100p
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<double>()); //-100
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<double>()); //0x15
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<double>()); //015
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<double>()); //0b100 => we will not support the binary prefix unless people REALLY want it
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<double>()); //9147483647
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<double>()); //0.111
}

TEST(sscanner, hasNextLongDouble) {
    std::string str = "123 not-a-number hi100 h00p 100p -100 0x15 015 0b100 9147483647 0.111";
    scanpp::sscanner scanner(str);

    ASSERT_TRUE(scanner.nextIs<long double>()); //123
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<long double>()); //not-a-number
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<long double>()); //hi100
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<long double>()); //h00p
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<long double>()); //100p
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<long double>()); //-100
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<long double>()); //0x15
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<long double>()); //015
    scanner.getNext();
    ASSERT_FALSE(scanner.nextIs<long double>()); //0b100 => we will not support the binary prefix unless people REALLY want it
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<long double>()); //9147483647
    scanner.getNext();
    ASSERT_TRUE(scanner.nextIs<long double>()); //0.111
}