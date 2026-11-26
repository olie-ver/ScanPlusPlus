#include <testpp/testpp.hpp>

#include "../../include/sscanner.hpp"

TEST(sscanner, getChar) {
    std::string str = "Hi hi";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(*scanner.getFirstChar(), 'H');
    ASSERT_EQ(*scanner.getNextChar(), 'i');
    ASSERT_EQ(*scanner.getNextChar(), ' ');
    ASSERT_EQ(*scanner.getNextChar(), 'h');
    ASSERT_EQ(*scanner.getNextChar(), 'i');
    ASSERT_EQ(scanner.getNextChar(), std::nullopt);

    scanner.seekg(0);

    scanner.getFirstChar();
    ASSERT_EQ(scanner.getNext(), "Hi");
    ASSERT_EQ(scanner.getNextChar(), 'h');
    ASSERT_EQ(scanner.getNext(), "hi");

    ASSERT_EQ(*scanner.getLastChar(), 'i');
    ASSERT_EQ(*scanner.getPrevChar(), 'h');
    ASSERT_EQ(*scanner.getPrevChar(), ' ');
    ASSERT_EQ(*scanner.getPrevChar(), 'i');
    ASSERT_EQ(*scanner.getPrevChar(), 'H');
    ASSERT_EQ(scanner.getPrevChar(), std::nullopt);

    scanner.getLastChar();

    ASSERT_EQ(scanner.getPrev(), "hi");
    ASSERT_EQ(scanner.getPrevChar(), ' ');
    ASSERT_EQ(scanner.getPrev(), "Hi");

    scanner.getFirstChar();
    ASSERT_EQ(scanner.getPrev(), "");
    scanner.getFirstChar();
    scanner.getNextChar();
    ASSERT_EQ(scanner.getPrev(), "Hi");

    char f = *scanner.getFirstChar();
    char c = *scanner.getNextChar();
    scanner.getNextChar();
    ASSERT_EQ(*scanner.getPrevChar(), c);
    ASSERT_EQ(*scanner.getPrevChar(), f);
}

TEST(sscanner, getBool) {
    // std::cout << "GETBOOLSTART" << std::endl;
    std::string str = "1 0 tRuE fAlsE T F 9 .";
    scanpp::sscanner scanner(str);

    ASSERT_TRUE(*scanner.getNextBool()); //1
    // std::optional<bool> ye = scanner.getNextBool();
    // std::cout << *ye << std::endl;
    ASSERT_FALSE(*scanner.getNextBool()); //0
    ASSERT_TRUE(*scanner.getNextBool()); //tRuE
    ASSERT_FALSE(*scanner.getNextBool()); //fAlsE
    ASSERT_TRUE(*scanner.getNextBool()); //T
    ASSERT_FALSE(*scanner.getNextBool()); //F
    ASSERT_TRUE(*scanner.getNextBool()); //9

    scanner.getLast();
    ASSERT_TRUE(*scanner.getPrevBool()); //9
    ASSERT_FALSE(*scanner.getPrevBool()); //F
    ASSERT_TRUE(*scanner.getPrevBool()); //T
    ASSERT_FALSE(*scanner.getPrevBool()); //fAlsE
    ASSERT_TRUE(*scanner.getPrevBool()); //tRuE
    ASSERT_FALSE(*scanner.getPrevBool()); //0
    ASSERT_TRUE(*scanner.getPrevBool()); //1
}

TEST(sscanner, getShort) {
    std::string str = "100 -99999 99999 3000";
    scanpp::sscanner scanner(str);

    ASSERT_TRUE(scanner.hasNextShort()); //100
    ASSERT_EQ(*scanner.getNextShort(), 100);
    ASSERT_FALSE(scanner.hasNextShort()); //-99999
    ASSERT_EQ(scanner.getNextShort(), std::nullopt);
    ASSERT_FALSE(scanner.hasNextShort()); //9999
    ASSERT_EQ(scanner.getNextShort(), std::nullopt);
    ASSERT_TRUE(scanner.hasNextShort()); //3000
    ASSERT_EQ(*scanner.getNextShort(), 3000);

    std::string str2 = "100 -99999 99999 3000 .";
    scanner.swap(str2);

    scanner.getLast();
    ASSERT_TRUE(scanner.hasPrevShort());
    ASSERT_EQ(*scanner.getPrevShort(), 3000);
    scanner.hasPrevShort();
    ASSERT_EQ(scanner.getPrevShort(), std::nullopt);
    scanner.hasPrevShort();
    ASSERT_EQ(scanner.getPrevShort(), std::nullopt);
    ASSERT_EQ(*scanner.getPrevShort(), 100);
}

TEST(sscanner, getUShort) {
    std::string str = "100 -99999 9999 -3000";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(*scanner.getNextUShort(), 100);
    ASSERT_EQ(scanner.getNextUShort(), std::nullopt);
    ASSERT_EQ(*scanner.getNextUShort(), 9999);
    ASSERT_EQ(scanner.getNextUShort(), std::nullopt);
    ASSERT_EQ(scanner.getNextUShort(), std::nullopt);

    std::string str2 = "100 -99999 9999 -3000 .";
    scanner.swap(str2);

    scanner.getLast();
    ASSERT_EQ(scanner.getPrevUShort(), std::nullopt);
    ASSERT_EQ(*scanner.getPrevUShort(), 9999);
    ASSERT_EQ(scanner.getPrevUShort(), std::nullopt);
    ASSERT_EQ(*scanner.getPrevUShort(), 100);
    ASSERT_EQ(scanner.getPrevUShort(), std::nullopt);
}

TEST(sscanner, getInt) {
    std::string str = "100 99999 -99999 99999999999 .";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(*scanner.getNextInt(), 100);
    ASSERT_EQ(*scanner.getNextInt(), 99999);
    ASSERT_EQ(*scanner.getNextInt(), -99999);
    ASSERT_EQ(scanner.getNextInt(), std::nullopt);
    ASSERT_EQ(scanner.getNextInt(), std::nullopt);

    scanner.getLast();
    ASSERT_EQ(scanner.getPrevInt(), std::nullopt);
    ASSERT_EQ(*scanner.getPrevInt(), -99999);
    ASSERT_EQ(*scanner.getPrevInt(), 99999);
    ASSERT_EQ(*scanner.getPrevInt(), 100);
    ASSERT_EQ(scanner.getPrevInt(), std::nullopt);
}

TEST(sscanner, getUInt) {
    std::string str = "100 99999 -99999 99999999999 .";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(*scanner.getNextUInt(), 100);
    ASSERT_EQ(*scanner.getNextUInt(), 99999);
    ASSERT_EQ(scanner.getNextUInt(), std::nullopt);
    ASSERT_EQ(scanner.getNextUInt(), std::nullopt);
    ASSERT_EQ(scanner.getNextUInt(), std::nullopt);

    scanner.getLast();
    ASSERT_EQ(scanner.getPrevUInt(), std::nullopt);
    ASSERT_EQ(scanner.getPrevUInt(), std::nullopt);
    ASSERT_EQ(*scanner.getPrevUInt(), 99999);
    ASSERT_EQ(*scanner.getPrevUInt(), 100);
    ASSERT_EQ(scanner.getPrevUInt(), std::nullopt);
}

TEST(sscanner, getLong) {
    std::string str = "100 99999 -99999 99999999999 .";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(*scanner.getNextLong(), 100);
    ASSERT_EQ(*scanner.getNextLong(), 99999);
    ASSERT_EQ(*scanner.getNextLong(), -99999);
    ASSERT_EQ(*scanner.getNextLong(), 99999999999);
    ASSERT_EQ(scanner.getNextLong(), std::nullopt);

    scanner.getLast();
    ASSERT_EQ(*scanner.getPrevLong(), 99999999999);
    ASSERT_EQ(*scanner.getPrevLong(), -99999);
    ASSERT_EQ(*scanner.getPrevLong(), 99999);
    ASSERT_EQ(*scanner.getPrevLong(), 100);
    ASSERT_EQ(scanner.getPrevLong(), std::nullopt);
}

TEST(sscanner, getULong) {
    std::string str = "100 99999 -99999 99999999999 .";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(*scanner.getNextULong(), 100);
    ASSERT_EQ(*scanner.getNextULong(), 99999);
    ASSERT_EQ(scanner.getNextULong(), std::nullopt);
    ASSERT_EQ(*scanner.getNextULong(), 99999999999);
    ASSERT_EQ(scanner.getNextULong(), std::nullopt);

    scanner.getLast();
    ASSERT_EQ(*scanner.getPrevULong(), 99999999999);
    ASSERT_EQ(scanner.getPrevULong(), std::nullopt);
    ASSERT_EQ(*scanner.getPrevULong(), 99999);
    ASSERT_EQ(*scanner.getPrevULong(), 100);
    ASSERT_EQ(scanner.getPrevULong(), std::nullopt);
}

TEST(sscanner, getLongLong) {
    std::string str = "100 99999 -99999 99999999999 .";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(*scanner.getNextLongLong(), 100);
    ASSERT_EQ(*scanner.getNextLongLong(), 99999);
    ASSERT_EQ(*scanner.getNextLongLong(), -99999);
    ASSERT_EQ(*scanner.getNextLongLong(), 99999999999);
    ASSERT_EQ(scanner.getNextLongLong(), std::nullopt);

    scanner.getLast();
    ASSERT_EQ(*scanner.getPrevLongLong(), 99999999999);
    ASSERT_EQ(*scanner.getPrevLongLong(), -99999);
    ASSERT_EQ(*scanner.getPrevLongLong(), 99999);
    ASSERT_EQ(*scanner.getPrevLongLong(), 100);
    ASSERT_EQ(scanner.getPrevLongLong(), std::nullopt);
}

TEST(sscanner, getULongLong) {
    std::string str = "100 99999 -99999 99999999999 .";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(*scanner.getNextULongLong(), 100);
    ASSERT_EQ(*scanner.getNextULongLong(), 99999);
    ASSERT_EQ(scanner.getNextULongLong(), std::nullopt);
    ASSERT_EQ(*scanner.getNextULongLong(), 99999999999);
    ASSERT_EQ(scanner.getNextULongLong(), std::nullopt);

    scanner.getLast();
    ASSERT_EQ(*scanner.getPrevULongLong(), 99999999999);
    ASSERT_EQ(scanner.getPrevULongLong(), std::nullopt);
    ASSERT_EQ(*scanner.getPrevULongLong(), 99999);
    ASSERT_EQ(*scanner.getPrevULongLong(), 100);
    ASSERT_EQ(scanner.getPrevULongLong(), std::nullopt);
}

TEST(sscanner, getFloat) {
    std::string str = "242345.21961549 428033.0844777 347411.93464539 484705.88404289 922876.81742749 .";
    scanpp::sscanner scanner(str);

    ASSERT_REL_NEAR(*scanner.getNextFloat(), 242345.21961549, 0.000001);
    ASSERT_REL_NEAR(*scanner.getNextFloat(), 428033.0844777, 0.000001);
    ASSERT_REL_NEAR(*scanner.getNextFloat(), 347411.93464539, 0.000001);
    ASSERT_REL_NEAR(*scanner.getNextFloat(), 484705.88404289, 0.000001);
    ASSERT_REL_NEAR(*scanner.getNextFloat(), 922876.81742749, 0.000001);

    scanner.getLast();
    ASSERT_REL_NEAR(*scanner.getPrevFloat(), 922876.81742749, 0.000001);
    ASSERT_REL_NEAR(*scanner.getPrevFloat(), 484705.88404289, 0.000001);
    ASSERT_REL_NEAR(*scanner.getPrevFloat(), 347411.93464539, 0.000001);
    ASSERT_REL_NEAR(*scanner.getPrevFloat(), 428033.0844777, 0.000001);
    ASSERT_REL_NEAR(*scanner.getPrevFloat(), 242345.21961549, 0.000001);
}

TEST(sscanner, getDouble) {
    std::string str = "242345.21961549 428033.0844777 347411.93464539 484705.88404289 922876.81742749 .";
    scanpp::sscanner scanner(str);

    ASSERT_REL_NEAR(*scanner.getNextDouble(), 242345.21961549, 0.000001);
    ASSERT_REL_NEAR(*scanner.getNextDouble(), 428033.0844777, 0.000001);
    ASSERT_REL_NEAR(*scanner.getNextDouble(), 347411.93464539, 0.000001);
    ASSERT_REL_NEAR(*scanner.getNextDouble(), 484705.88404289, 0.000001);
    ASSERT_REL_NEAR(*scanner.getNextDouble(), 922876.81742749, 0.000001);

    scanner.getLast();
    ASSERT_REL_NEAR(*scanner.getPrevDouble(), 922876.81742749, 0.000001);
    ASSERT_REL_NEAR(*scanner.getPrevDouble(), 484705.88404289, 0.000001);
    ASSERT_REL_NEAR(*scanner.getPrevDouble(), 347411.93464539, 0.000001);
    ASSERT_REL_NEAR(*scanner.getPrevDouble(), 428033.0844777, 0.000001);
    ASSERT_REL_NEAR(*scanner.getPrevDouble(), 242345.21961549, 0.000001);
}

TEST(sscanner, getLongDouble) {
    std::string str = "242345.21961549 428033.0844777 347411.93464539 484705.88404289 922876.81742749 .";
    scanpp::sscanner scanner(str);

    ASSERT_REL_NEAR(*scanner.getNextLongDouble(), 242345.21961549, 0.000001);
    ASSERT_REL_NEAR(*scanner.getNextLongDouble(), 428033.0844777, 0.000001);
    ASSERT_REL_NEAR(*scanner.getNextLongDouble(), 347411.93464539, 0.000001);
    ASSERT_REL_NEAR(*scanner.getNextLongDouble(), 484705.88404289, 0.000001);
    ASSERT_REL_NEAR(*scanner.getNextLongDouble(), 922876.81742749, 0.000001);

    scanner.getLast();
    ASSERT_REL_NEAR(*scanner.getPrevLongDouble(), 922876.81742749, 0.000001);
    ASSERT_REL_NEAR(*scanner.getPrevLongDouble(), 484705.88404289, 0.000001);
    ASSERT_REL_NEAR(*scanner.getPrevLongDouble(), 347411.93464539, 0.000001);
    ASSERT_REL_NEAR(*scanner.getPrevLongDouble(), 428033.0844777, 0.000001);
    ASSERT_REL_NEAR(*scanner.getPrevLongDouble(), 242345.21961549, 0.000001);
}