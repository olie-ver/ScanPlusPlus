#include <testpp/testpp.hpp>
#include <iostream>

#include "../../include/fscanner.hpp"

// TEST(fscanner, size_and_swap) {
//     scanpp::fscanner scanner("tests/fscanner/files/500loremipsum.txt");
//     ASSERT_EQ(scanner.size(), 500);

//     scanner.swap("tests/fscanner/files/1026buffer.txt");
//     ASSERT_EQ(scanner.size(), 1026);

//     scanner.swap("tests/fscanner/files/2048whitespace.txt");
//     ASSERT_EQ(scanner.size(), 2048);

//     scanner.swap("tests/fscanner/files/4112loremipsum.txt");
//     ASSERT_EQ(scanner.size(), 4112);

//     scanner.swap("tests/fscanner/files/chaoticbuffering.txt");
//     ASSERT_EQ(scanner.size(), 1756);
// }