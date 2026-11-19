#include <testpp/testpp.hpp>

#include "../../include/iscanner.hpp"
#include "global.hpp"

inline TEST(iscanner, hasNext) {
    scanner.clear();
    ASSERT_TRUE(scanner.hasNext());

    scanner.getNext();
    ASSERT_TRUE(scanner.hasNext());
}

inline TEST(iscanner, hasPrev) {
    scanner.clear();
    ASSERT_EQ(scanner.tellg(), 0);
    ASSERT_FALSE(scanner.hasPrev());
    ASSERT_EQ(scanner.getNext(), "mameemamow");
    ASSERT_TRUE(scanner.hasPrev());
}