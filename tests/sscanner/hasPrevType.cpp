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
    ASSERT_FALSE(scanner.hasPrevBool()); //001
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevBool()); //up
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevBool()); //what's
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevBool()); //1
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevBool()); //0
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevBool()); //F
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevBool()); //T
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevBool()); //fAlSe
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevBool()); //FALSE
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevBool()); //TrUe
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevBool()); //TRUE
}

TEST(sscanner, hasPrevShort) {
    std::string str = "123 not-a-number hi100 h00p 100p -100 0x15 015 0b100 9147483647 -9147483647 .";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(scanner.getLast(), "."); // .
    ASSERT_FALSE(scanner.hasPrevShort()); //-9147483647
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevShort()); //9147483647
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevShort()); //0b100 => we will not support the binary prefix unless people REALLY want it
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevShort()); //015
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevShort()); //0x15
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevShort()); //-100
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevShort()); //100p
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevShort()); //h00p
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevShort()); //hi100
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevShort()); //not-a-number
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevShort()); //123
}

TEST(sscanner, hasPrevUShort) {
    std::string str = "123 not-a-number hi100 h00p 100p -100 0x15 015 0b100 9147483647 -9147483647 .";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(scanner.getLast(), "."); // .
    ASSERT_FALSE(scanner.hasPrevUShort()); //-9147483647
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevUShort()); //9147483647
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevUShort()); //0b100 => we will not support the binary prefix unless people REALLY want it
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevUShort()); //015
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevUShort()); //0x15
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevUShort()); //-100
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevUShort()); //100p
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevUShort()); //h00p
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevUShort()); //hi100
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevUShort()); //not-a-number
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevUShort()); //123
}

TEST(sscanner, hasPrevInt) {
    std::string str = "123 hi -500";
    scanpp::sscanner scanner(str);

    ASSERT_FALSE(scanner.hasPrevInt()); //False because -500 is the last, not the previous
    scanner.getLast();
    ASSERT_FALSE(scanner.hasPrevInt());
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevInt());

    std::string str2 = "123 not-a-number hi100 h00p 100p -100 0x15 015 0b100 9147483647 .";
    scanner.swap(str2);

    ASSERT_EQ(scanner.getLast(), "."); // .
    ASSERT_FALSE(scanner.hasPrevInt()); //9147483647
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevInt()); //0b100 => we will not support the binary prefix unless people REALLY want it
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevInt()); //015
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevInt()); //0x15
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevInt()); //-100
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevInt()); //100p
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevInt()); //h00p
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevInt()); //hi100
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevInt()); //not-a-number
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevInt()); //123
}

TEST(sscanner, hasPrevUInt) {
    std::string str = "123 not-a-number hi100 h00p 100p -100 0x15 015 0b100 9147483647 .";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(scanner.getLast(), "."); // .
    ASSERT_FALSE(scanner.hasPrevUInt()); //9147483647
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevUInt()); //0b100 => we will not support the binary prefix unless people REALLY want it
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevUInt()); //015
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevUInt()); //0x15
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevUInt()); //-100
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevUInt()); //100p
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevUInt()); //h00p
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevUInt()); //hi100
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevUInt()); //not-a-number
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevUInt()); //123
}

TEST(sscanner, hasPrevLong) {
    std::string str = "123 not-a-number hi100 h00p 100p -100 0x15 015 0b100 9147483647 .";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(scanner.getLast(), "."); // .
    ASSERT_TRUE(scanner.hasPrevLong()); //9147483647
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevLong()); //0b100 => we will not support the binary prefix unless people REALLY want it
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevLong()); //015
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevLong()); //0x15
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevLong()); //-100
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevLong()); //100p
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevLong()); //h00p
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevLong()); //hi100
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevLong()); //not-a-number
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevLong()); //123
}

TEST(sscanner, hasPrevULong) {
    std::string str = "123 not-a-number hi100 h00p 100p -100 0x15 015 0b100 9147483647 .";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(scanner.getLast(), "."); // .
    ASSERT_TRUE(scanner.hasPrevULong()); //9147483647
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevULong()); //0b100 => we will not support the binary prefix unless people REALLY want it
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevULong()); //015
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevULong()); //0x15
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevULong()); //-100
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevULong()); //100p
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevULong()); //h00p
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevULong()); //hi100
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevULong()); //not-a-number
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevULong()); //123
}

TEST(sscanner, hasPrevLongLong) {
    std::string str = "123 not-a-number hi100 h00p 100p -100 0x15 015 0b100 9147483647 .";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(scanner.getLast(), "."); // .
    ASSERT_TRUE(scanner.hasPrevLongLong()); //9147483647
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevLongLong()); //0b100 => we will not support the binary prefix unless people REALLY want it
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevLongLong()); //015
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevLongLong()); //0x15
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevLongLong()); //-100
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevLongLong()); //100p
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevLongLong()); //h00p
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevLongLong()); //hi100
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevLongLong()); //not-a-number
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevLongLong()); //123
}

TEST(sscanner, hasPrevULongLong) {
    std::string str = "123 not-a-number hi100 h00p 100p -100 0x15 015 0b100 9147483647 .";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(scanner.getLast(), "."); // .
    ASSERT_TRUE(scanner.hasPrevULongLong()); //9147483647
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevULongLong()); //0b100 => we will not support the binary prefix unless people REALLY want it
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevULongLong()); //015
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevULongLong()); //0x15
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevULongLong()); //-100
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevULongLong()); //100p
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevULongLong()); //h00p
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevULongLong()); //hi100
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevULongLong()); //not-a-number
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevULongLong()); //123
}

TEST(sscanner, hasPrevFloat) {
    std::string str = "123 not-a-number hi100 h00p 100p -100 0x15 015 0b100 9147483647 0.111 .";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(scanner.getLast(), "."); // .
    ASSERT_TRUE(scanner.hasPrevFloat()); //0.111
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevFloat()); //9147483647
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevFloat()); //0b100 => we will not support the binary prefix unless people REALLY want it
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevFloat()); //015
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevFloat()); //0x15
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevFloat()); //-100
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevFloat()); //100p
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevFloat()); //h00p
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevFloat()); //hi100
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevFloat()); //not-a-number
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevFloat()); //123
}

TEST(sscanner, hasPrevDouble) {
    std::string str = "123 not-a-number hi100 h00p 100p -100 0x15 015 0b100 9147483647 0.111 .";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(scanner.getLast(), "."); // .
    ASSERT_TRUE(scanner.hasPrevDouble()); //0.111
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevDouble()); //9147483647
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevDouble()); //0b100 => we will not support the binary prefix unless people REALLY want it
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevDouble()); //015
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevDouble()); //0x15
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevDouble()); //-100
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevDouble()); //100p
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevDouble()); //h00p
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevDouble()); //hi100
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevDouble()); //not-a-number
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevDouble()); //123
}

TEST(sscanner, hasPrevLongDouble) {
    std::string str = "123 not-a-number hi100 h00p 100p -100 0x15 015 0b100 9147483647 0.111 .";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(scanner.getLast(), "."); // .
    ASSERT_TRUE(scanner.hasPrevLongDouble()); //0.111
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevLongDouble()); //9147483647
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevLongDouble()); //0b100 => we will not support the binary prefix unless people REALLY want it
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevLongDouble()); //015
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevLongDouble()); //0x15
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevLongDouble()); //-100
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevLongDouble()); //100p
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevLongDouble()); //h00p
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevLongDouble()); //hi100
    scanner.getPrev();
    ASSERT_FALSE(scanner.hasPrevLongDouble()); //not-a-number
    scanner.getPrev();
    ASSERT_TRUE(scanner.hasPrevLongDouble()); //123
}