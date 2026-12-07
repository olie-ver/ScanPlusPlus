#include <testpp/testpp.hpp>

#include "../../include/sscanner.hpp"

TEST(sscanner, tellg_hasNext) {
    std::string str1 = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Integer egestas.";
    scanpp::sscanner scan1(str1);
    ASSERT_EQ(scan1.getNext(), "Lorem");
    ASSERT_EQ(scan1.tellg(), 5);
    ASSERT_EQ(scan1.getNext(), "ipsum");
    ASSERT_EQ(scan1.tellg(), 11);
    ASSERT_EQ(scan1.getNext(), "dolor");
    ASSERT_EQ(scan1.tellg(), 17);
    ASSERT_EQ(scan1.getNext(), "sit");
    ASSERT_EQ(scan1.tellg(), 21);
    ASSERT_EQ(scan1.getNext(), "amet,");
    ASSERT_EQ(scan1.tellg(), 27);
    ASSERT_EQ(scan1.getNext(), "consectetur");
    ASSERT_EQ(scan1.tellg(), 39);
    ASSERT_EQ(scan1.getNext(), "adipiscing");
    ASSERT_EQ(scan1.tellg(), 50);
    ASSERT_EQ(scan1.getNext(), "elit.");
    ASSERT_EQ(scan1.tellg(), 56);
    ASSERT_EQ(scan1.getNext(), "Integer");
    ASSERT_EQ(scan1.tellg(), 64);
    ASSERT_EQ(scan1.getNext(), "egestas.");
    ASSERT_EQ(scan1.tellg(), 73);
    ASSERT_EQ(scan1.getNext(), "");
    ASSERT_EQ(scan1.tellg(), 73);

    std::string_view str2 = "Nam feugiat, nisi ut cursus.";
    scan1.swap(str2);
    ASSERT_EQ(scan1.getNext(), "Nam");
    ASSERT_EQ(scan1.tellg(), 3);
    ASSERT_EQ(scan1.getNext(), "feugiat,");
    ASSERT_EQ(scan1.tellg(), 12);
    ASSERT_EQ(scan1.getNext(), "nisi");
    ASSERT_EQ(scan1.tellg(), 17);
    ASSERT_EQ(scan1.getNext(), "ut");
    ASSERT_EQ(scan1.tellg(), 20);
    ASSERT_EQ(scan1.getNext(), "cursus.");
    ASSERT_EQ(scan1.tellg(), 28);
    ASSERT_EQ(scan1.getNext(), "");
    ASSERT_EQ(scan1.tellg(), 28);
}

TEST(sscanner, tellg_hasFirst) {
    std::string str1 = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Integer egestas.";
    scanpp::sscanner scan1(str1);
    ASSERT_EQ(scan1.getFirst(), "Lorem");
    ASSERT_EQ(scan1.tellg(), 5);
    ASSERT_EQ(scan1.getNext(), "ipsum");
    ASSERT_EQ(scan1.tellg(), 11);
    ASSERT_EQ(scan1.getNext(), "dolor");
    ASSERT_EQ(scan1.tellg(), 17);
    ASSERT_EQ(scan1.getNext(), "sit");
    ASSERT_EQ(scan1.tellg(), 21);
    ASSERT_EQ(scan1.getNext(), "amet,");
    ASSERT_EQ(scan1.tellg(), 27);
    ASSERT_EQ(scan1.getNext(), "consectetur");
    ASSERT_EQ(scan1.tellg(), 39);
    ASSERT_EQ(scan1.getNext(), "adipiscing");
    ASSERT_EQ(scan1.tellg(), 50);
    ASSERT_EQ(scan1.getFirst(), "Lorem");
    ASSERT_EQ(scan1.tellg(), 5);

    std::string_view str2 = "Nam feugiat, nisi ut cursus.";
    scan1.swap(str2);
    ASSERT_EQ(scan1.getFirst(), "Nam");
    ASSERT_EQ(scan1.tellg(), 3);
    ASSERT_EQ(scan1.getNext(), "feugiat,");
    ASSERT_EQ(scan1.tellg(), 12);
    ASSERT_EQ(scan1.getFirst(), "Nam");
    ASSERT_EQ(scan1.tellg(), 3);
    ASSERT_EQ(scan1.getNext(), "feugiat,");
    ASSERT_EQ(scan1.tellg(), 12);
    ASSERT_EQ(scan1.getNext(), "nisi");
    ASSERT_EQ(scan1.tellg(), 17);
    ASSERT_EQ(scan1.getNext(), "ut");
    ASSERT_EQ(scan1.tellg(), 20);
    ASSERT_EQ(scan1.getNext(), "cursus.");
    ASSERT_EQ(scan1.tellg(), 28);
    ASSERT_EQ(scan1.getNext(), "");
    ASSERT_EQ(scan1.tellg(), 28);
    ASSERT_EQ(scan1.getFirst(), "Nam");
    ASSERT_EQ(scan1.tellg(), 3);
}

TEST(sscanner, tellg_getPrev) {
    std::string str1 = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Integer egestas. .";
    scanpp::sscanner scan1(str1);
    ASSERT_EQ(scan1.getLast(), ".");
    ASSERT_EQ(scan1.tellg(), 74); //Would be 75, but since it's reading backwards, it's at 74
    ASSERT_EQ(scan1.getPrev(), "egestas.");
    ASSERT_EQ(scan1.tellg(), 65);
    ASSERT_EQ(scan1.getPrev(), "Integer");
    ASSERT_EQ(scan1.tellg(), 57);
    ASSERT_EQ(scan1.getPrev(), "elit.");
    ASSERT_EQ(scan1.tellg(), 51);
    ASSERT_EQ(scan1.getPrev(), "adipiscing");
    ASSERT_EQ(scan1.tellg(), 40);
    ASSERT_EQ(scan1.getPrev(), "consectetur");
    ASSERT_EQ(scan1.tellg(), 28);
    ASSERT_EQ(scan1.getPrev(), "amet,");
    ASSERT_EQ(scan1.tellg(), 22);
    ASSERT_EQ(scan1.getPrev(), "sit");
    ASSERT_EQ(scan1.tellg(), 18);
    ASSERT_EQ(scan1.getPrev(), "dolor");
    ASSERT_EQ(scan1.tellg(), 12);
    ASSERT_EQ(scan1.getPrev(), "ipsum");
    ASSERT_EQ(scan1.tellg(), 6);
    ASSERT_EQ(scan1.getPrev(), "Lorem");
    ASSERT_EQ(scan1.tellg(), 0);
    ASSERT_EQ(scan1.getPrev(), "");
    ASSERT_EQ(scan1.tellg(), 0);
}

TEST(sscanner, tellg_getLast) {
    std::string str1 = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Integer egestas.";
    scanpp::sscanner scan1(str1);
    ASSERT_EQ(scan1.getLast(), "egestas.");
    ASSERT_EQ(scan1.tellg(), 65);
    ASSERT_EQ(scan1.getPrev(), "Integer");
    ASSERT_EQ(scan1.tellg(), 57);
    ASSERT_EQ(scan1.getPrev(), "elit.");
    ASSERT_EQ(scan1.tellg(), 51);
    ASSERT_EQ(scan1.getPrev(), "adipiscing");
    ASSERT_EQ(scan1.tellg(), 40);
    ASSERT_EQ(scan1.getPrev(), "consectetur");
    ASSERT_EQ(scan1.tellg(), 28);
    ASSERT_EQ(scan1.getPrev(), "amet,");
    ASSERT_EQ(scan1.tellg(), 22);
    ASSERT_EQ(scan1.getPrev(), "sit");
    ASSERT_EQ(scan1.tellg(), 18);
    ASSERT_EQ(scan1.getPrev(), "dolor");
    ASSERT_EQ(scan1.getLast(), "egestas.");
    ASSERT_EQ(scan1.tellg(), 65);
}