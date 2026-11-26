#include <testpp/testpp.hpp>

#include "../../include/sscanner.hpp"

TEST(sscanner, hasPrevChar) {
    std::string str = "hi there";
    scanpp::sscanner scanner(str);

    ASSERT_FALSE(scanner.hasPrevChar());
    scanner.seekg(str.size());
    ASSERT_TRUE(scanner.hasPrevChar());
} 

TEST(sscanner, hasPrevUChar) {
    std::string str = "hi there";
    scanpp::sscanner scanner(str);

    ASSERT_FALSE(scanner.hasPrevUChar());
    scanner.seekg(str.size());
    ASSERT_TRUE(scanner.hasPrevUChar());
}

TEST(sscanner, hasPrevBool) {
    std::string str = "TRUE TrUe FALSE fAlSe T F 0 1 what's up 001 .";
    scanpp::sscanner scanner(str);

    scanner.getLast();
    ASSERT_TRUE(scanner.prevIs<bool>()); //001
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<bool>()); //up
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<bool>()); //what's
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<bool>()); //1
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<bool>()); //0
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<bool>()); //F
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<bool>()); //T
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<bool>()); //fAlSe
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<bool>()); //FALSE
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<bool>()); //TrUe
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<bool>()); //TRUE
}

TEST(sscanner, hasPrevShort) {
    std::string str = "123 not-a-number hi100 h00p 100p -100 0x15 015 0b100 9147483647 -9147483647 .";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(scanner.getLast(), "."); // .
    ASSERT_FALSE(scanner.prevIs<short>()); //-9147483647
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<short>()); //9147483647
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<short>()); //0b100 => we will not support the binary prefix unless people REALLY want it
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<short>()); //015
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<short>()); //0x15
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<short>()); //-100
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<short>()); //100p
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<short>()); //h00p
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<short>()); //hi100
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<short>()); //not-a-number
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<short>()); //123
}

TEST(sscanner, hasPrevUShort) {
    std::string str = "123 not-a-number hi100 h00p 100p -100 0x15 015 0b100 9147483647 -9147483647 .";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(scanner.getLast(), "."); // .
    ASSERT_FALSE(scanner.prevIs<unsigned short>()); //-9147483647
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<unsigned short>()); //9147483647
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<unsigned short>()); //0b100 => we will not support the binary prefix unless people REALLY want it
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<unsigned short>()); //015
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<unsigned short>()); //0x15
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<unsigned short>()); //-100
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<unsigned short>()); //100p
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<unsigned short>()); //h00p
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<unsigned short>()); //hi100
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<unsigned short>()); //not-a-number
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<unsigned short>()); //123
}

TEST(sscanner, hasPrevInt) {
    std::string str = "123 hi -500";
    scanpp::sscanner scanner(str);

    ASSERT_FALSE(scanner.prevIs<int>()); //False because -500 is the last, not the previous
    scanner.getLast();
    ASSERT_FALSE(scanner.prevIs<int>());
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<int>());

    std::string str2 = "123 not-a-number hi100 h00p 100p -100 0x15 015 0b100 9147483647 .";
    scanner.swap(str2);

    ASSERT_EQ(scanner.getLast(), "."); // .
    ASSERT_FALSE(scanner.prevIs<int>()); //9147483647
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<int>()); //0b100 => we will not support the binary prefix unless people REALLY want it
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<int>()); //015
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<int>()); //0x15
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<int>()); //-100
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<int>()); //100p
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<int>()); //h00p
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<int>()); //hi100
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<int>()); //not-a-number
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<int>()); //123
}

TEST(sscanner, hasPrevUInt) {
    std::string str = "123 not-a-number hi100 h00p 100p -100 0x15 015 0b100 9147483647 .";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(scanner.getLast(), "."); // .
    ASSERT_FALSE(scanner.prevIs<unsigned int>()); //9147483647
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<unsigned int>()); //0b100 => we will not support the binary prefix unless people REALLY want it
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<unsigned int>()); //015
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<unsigned int>()); //0x15
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<unsigned int>()); //-100
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<unsigned int>()); //100p
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<unsigned int>()); //h00p
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<unsigned int>()); //hi100
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<unsigned int>()); //not-a-number
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<unsigned int>()); //123
}

TEST(sscanner, hasPrevLong) {
    std::string str = "123 not-a-number hi100 h00p 100p -100 0x15 015 0b100 9147483647 .";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(scanner.getLast(), "."); // .
    ASSERT_TRUE(scanner.prevIs<long>()); //9147483647
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<long>()); //0b100 => we will not support the binary prefix unless people REALLY want it
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<long>()); //015
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<long>()); //0x15
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<long>()); //-100
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<long>()); //100p
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<long>()); //h00p
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<long>()); //hi100
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<long>()); //not-a-number
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<long>()); //123
}

TEST(sscanner, hasPrevULong) {
    std::string str = "123 not-a-number hi100 h00p 100p -100 0x15 015 0b100 9147483647 .";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(scanner.getLast(), "."); // .
    ASSERT_TRUE(scanner.prevIs<unsigned long>()); //9147483647
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<unsigned long>()); //0b100 => we will not support the binary prefix unless people REALLY want it
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<unsigned long>()); //015
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<unsigned long>()); //0x15
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<unsigned long>()); //-100
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<unsigned long>()); //100p
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<unsigned long>()); //h00p
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<unsigned long>()); //hi100
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<unsigned long>()); //not-a-number
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<unsigned long>()); //123
}

TEST(sscanner, hasPrevLongLong) {
    std::string str = "123 not-a-number hi100 h00p 100p -100 0x15 015 0b100 9147483647 .";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(scanner.getLast(), "."); // .
    ASSERT_TRUE(scanner.prevIs<long long>()); //9147483647
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<long long>()); //0b100 => we will not support the binary prefix unless people REALLY want it
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<long long>()); //015
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<long long>()); //0x15
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<long long>()); //-100
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<long long>()); //100p
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<long long>()); //h00p
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<long long>()); //hi100
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<long long>()); //not-a-number
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<long long>()); //123
}

TEST(sscanner, hasPrevULongLong) {
    std::string str = "123 not-a-number hi100 h00p 100p -100 0x15 015 0b100 9147483647 .";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(scanner.getLast(), "."); // .
    ASSERT_TRUE(scanner.prevIs<unsigned long long>()); //9147483647
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<unsigned long long>()); //0b100 => we will not support the binary prefix unless people REALLY want it
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<unsigned long long>()); //015
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<unsigned long long>()); //0x15
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<unsigned long long>()); //-100
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<unsigned long long>()); //100p
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<unsigned long long>()); //h00p
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<unsigned long long>()); //hi100
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<unsigned long long>()); //not-a-number
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<unsigned long long>()); //123
}

TEST(sscanner, hasPrevFloat) {
    std::string str = "123 not-a-number hi100 h00p 100p -100 0x15 015 0b100 9147483647 0.111 .";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(scanner.getLast(), "."); // .
    ASSERT_TRUE(scanner.prevIs<float>()); //0.111
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<float>()); //9147483647
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<float>()); //0b100 => we will not support the binary prefix unless people REALLY want it
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<float>()); //015
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<float>()); //0x15
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<float>()); //-100
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<float>()); //100p
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<float>()); //h00p
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<float>()); //hi100
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<float>()); //not-a-number
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<float>()); //123
}

TEST(sscanner, hasPrevDouble) {
    std::string str = "123 not-a-number hi100 h00p 100p -100 0x15 015 0b100 9147483647 0.111 .";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(scanner.getLast(), "."); // .
    ASSERT_TRUE(scanner.prevIs<double>()); //0.111
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<double>()); //9147483647
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<double>()); //0b100 => we will not support the binary prefix unless people REALLY want it
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<double>()); //015
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<double>()); //0x15
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<double>()); //-100
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<double>()); //100p
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<double>()); //h00p
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<double>()); //hi100
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<double>()); //not-a-number
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<double>()); //123
}

TEST(sscanner, hasPrevLongDouble) {
    std::string str = "123 not-a-number hi100 h00p 100p -100 0x15 015 0b100 9147483647 0.111 .";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(scanner.getLast(), "."); // .
    ASSERT_TRUE(scanner.prevIs<long double>()); //0.111
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<long double>()); //9147483647
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<long double>()); //0b100 => we will not support the binary prefix unless people REALLY want it
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<long double>()); //015
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<long double>()); //0x15
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<long double>()); //-100
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<long double>()); //100p
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<long double>()); //h00p
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<long double>()); //hi100
    scanner.getPrev();
    ASSERT_FALSE(scanner.prevIs<long double>()); //not-a-number
    scanner.getPrev();
    ASSERT_TRUE(scanner.prevIs<long double>()); //123
}