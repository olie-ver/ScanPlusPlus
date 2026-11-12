#include <testpp/testpp.hpp>

#include "../../include/iscanner.hpp"

// TEST(iscanner, constructor_cin) {
//     scanpp::iscanner scanner(std::cin);

//     scanner.getNext();
// }

TEST(iscanner, constructor_stringstream) {
    std::istringstream input("WHOOOOO YEAHHHH");
    scanpp::iscanner scanner(input);

    scanner.getNext();
    scanner.getNext();
    scanner.getNext();
}