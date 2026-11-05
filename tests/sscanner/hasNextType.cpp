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

    ASSERT_TRUE(scanner.hasNextBool());
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextBool());
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextBool());
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextBool());
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextBool());
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextBool());
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextBool());
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextBool());
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextBool());
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextBool());
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextBool());
}

TEST(sscanner, hasNextShort) {
    std::string str = "123 not-a-number hi100 h00p 100p -100 0x15 015 0b100 9147483647 -9147483647";
    scanpp::sscanner scanner(str);

    ASSERT_TRUE(scanner.hasNextShort()); //123
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextShort()); //not-a-number
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextShort()); //hi100
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextShort()); //h00p
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextShort()); //100p
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextShort()); //-100
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextShort()); //0x15
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextShort()); //015
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextShort()); //0b100 => we will not support the binary prefix unless people REALLY want it
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextShort()); //9147483647
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextShort()); //-9147483647
}

TEST(sscanner, hasNextUShort) {
    std::string str = "123 not-a-number hi100 h00p 100p -100 0x15 015 0b100 9147483647 -9147483647";
    scanpp::sscanner scanner(str);

    ASSERT_TRUE(scanner.hasNextUShort()); //123
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextUShort()); //not-a-number
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextUShort()); //hi100
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextUShort()); //h00p
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextUShort()); //100p
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextUShort()); //-100
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextUShort()); //0x15
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextUShort()); //015
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextUShort()); //0b100 => we will not support the binary prefix unless people REALLY want it
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextUShort()); //9147483647
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextUShort()); //-9147483647
}

TEST(sscanner, hasNextInt) {
    std::string str = "123 not-a-number hi100 h00p 100p -100 0x15 015 0b100 9147483647";
    scanpp::sscanner scanner(str);

    ASSERT_TRUE(scanner.hasNextInt()); //123
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextInt()); //not-a-number
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextInt()); //hi100
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextInt()); //h00p
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextInt()); //100p
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextInt()); //-100
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextInt()); //0x15
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextInt()); //015
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextInt()); //0b100 => we will not support the binary prefix unless people REALLY want it
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextInt()); //9147483647
}

TEST(sscanner, hasNextUInt) {
    std::string str = "123 not-a-number hi100 h00p 100p -100 0x15 015 0b100 9147483647";
    scanpp::sscanner scanner(str);

    ASSERT_TRUE(scanner.hasNextUInt()); //123
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextUInt()); //not-a-number
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextUInt()); //hi100
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextUInt()); //h00p
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextUInt()); //100p
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextUInt()); //-100
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextUInt()); //0x15
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextUInt()); //015
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextUInt()); //0b100 => we will not support the binary prefix unless people REALLY want it
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextUInt()); //9147483647
}

TEST(sscanner, hasNextLong) {
    std::string str = "123 not-a-number hi100 h00p 100p -100 0x15 015 0b100 9147483647";
    scanpp::sscanner scanner(str);

    ASSERT_TRUE(scanner.hasNextLong()); //123
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextLong()); //not-a-number
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextLong()); //hi100
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextLong()); //h00p
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextLong()); //100p
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextLong()); //-100
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextLong()); //0x15
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextLong()); //015
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextLong()); //0b100 => we will not support the binary prefix unless people REALLY want it
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextLong()); //9147483647
}

TEST(sscanner, hasNextULong) {
    std::string str = "123 not-a-number hi100 h00p 100p -100 0x15 015 0b100 9147483647";
    scanpp::sscanner scanner(str);

    ASSERT_TRUE(scanner.hasNextULong()); //123
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextULong()); //not-a-number
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextULong()); //hi100
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextULong()); //h00p
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextULong()); //100p
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextULong()); //-100
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextULong()); //0x15
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextULong()); //015
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextULong()); //0b100 => we will not support the binary prefix unless people REALLY want it
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextULong()); //9147483647
}

TEST(sscanner, hasNextLongLong) {
    std::string str = "123 not-a-number hi100 h00p 100p -100 0x15 015 0b100 9147483647";
    scanpp::sscanner scanner(str);

    ASSERT_TRUE(scanner.hasNextLongLong()); //123
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextLongLong()); //not-a-number
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextLongLong()); //hi100
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextLongLong()); //h00p
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextLongLong()); //100p
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextLongLong()); //-100
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextLongLong()); //0x15
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextLongLong()); //015
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextLongLong()); //0b100 => we will not support the binary prefix unless people REALLY want it
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextLongLong()); //9147483647
}

TEST(sscanner, hasNextULongLong) {
    std::string str = "123 not-a-number hi100 h00p 100p -100 0x15 015 0b100 9147483647";
    scanpp::sscanner scanner(str);

    ASSERT_TRUE(scanner.hasNextULongLong()); //123
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextULongLong()); //not-a-number
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextULongLong()); //hi100
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextULongLong()); //h00p
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextULongLong()); //100p
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextULongLong()); //-100
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextULongLong()); //0x15
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextULongLong()); //015
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextULongLong()); //0b100 => we will not support the binary prefix unless people REALLY want it
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextULongLong()); //9147483647
}

TEST(sscanner, hasNextFloat) {
    std::string str = "123 not-a-number hi100 h00p 100p -100 0x15 015 0b100 9147483647 0.111";
    scanpp::sscanner scanner(str);

    ASSERT_TRUE(scanner.hasNextFloat()); //123
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextFloat()); //not-a-number
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextFloat()); //hi100
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextFloat()); //h00p
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextFloat()); //100p
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextFloat()); //-100
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextFloat()); //0x15
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextFloat()); //015
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextFloat()); //0b100 => we will not support the binary prefix unless people REALLY want it
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextFloat()); //9147483647
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextFloat()); //0.111
}

TEST(sscanner, hasNextDouble) {
    std::string str = "123 not-a-number hi100 h00p 100p -100 0x15 015 0b100 9147483647 0.111";
    scanpp::sscanner scanner(str);

    ASSERT_TRUE(scanner.hasNextDouble()); //123
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextDouble()); //not-a-number
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextDouble()); //hi100
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextDouble()); //h00p
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextDouble()); //100p
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextDouble()); //-100
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextDouble()); //0x15
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextDouble()); //015
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextDouble()); //0b100 => we will not support the binary prefix unless people REALLY want it
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextDouble()); //9147483647
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextDouble()); //0.111
}

TEST(sscanner, hasNextLongDouble) {
    std::string str = "123 not-a-number hi100 h00p 100p -100 0x15 015 0b100 9147483647 0.111";
    scanpp::sscanner scanner(str);

    ASSERT_TRUE(scanner.hasNextLongDouble()); //123
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextLongDouble()); //not-a-number
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextLongDouble()); //hi100
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextLongDouble()); //h00p
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextLongDouble()); //100p
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextLongDouble()); //-100
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextLongDouble()); //0x15
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextLongDouble()); //015
    scanner.getNext();
    ASSERT_FALSE(scanner.hasNextLongDouble()); //0b100 => we will not support the binary prefix unless people REALLY want it
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextLongDouble()); //9147483647
    scanner.getNext();
    ASSERT_TRUE(scanner.hasNextLongDouble()); //0.111
}