#include <testpp/testpp.hpp>

#include "../../include/iscanner.hpp"
#include "global.hpp"

inline TEST(iscanner, hasNext) {
    scanner.clear();
    ASSERT_TRUE(scanner.hasNext());

    ASSERT_EQ(scanner.getNext(), "Okie"); //10
    ASSERT_TRUE(scanner.hasNext()); //11
}

inline TEST(iscanner, hasPrev) {
    scanner.clear();
    ASSERT_EQ(scanner.tellg(), 0);
    ASSERT_FALSE(scanner.hasPrev());
    ASSERT_EQ(scanner.getNext(), "mameemamow"); //11
    ASSERT_FALSE(scanner.hasPrev());
}