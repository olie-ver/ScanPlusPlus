#include <testpp/testpp.hpp>
#include <iostream>

#include "split.hpp"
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

// TEST(fscanner, tellg) {
//     scanpp::fscanner scanner("tests/fscanner/files/500loremipsum.txt");
//     ASSERT_EQ(scanner.size(), 500);

//     ASSERT_EQ(scanner.tellg(), 0);
//     ASSERT_EQ(scanner.getNext(), "Lorem");
//     ASSERT_EQ(scanner.tellg(), 5);
//     ASSERT_EQ(scanner.getNext(), "ipsum");
//     ASSERT_EQ(scanner.tellg(), 11);
//     ASSERT_EQ(scanner.getNext(), "dolor");
//     ASSERT_EQ(scanner.tellg(), 17);
//     ASSERT_EQ(scanner.getNext(), "sit");
//     ASSERT_EQ(scanner.tellg(), 21);
//     ASSERT_EQ(scanner.getNext(), "amet,");
//     ASSERT_EQ(scanner.tellg(), 27);
//     ASSERT_EQ(scanner.getNext(), "consectetur");
//     ASSERT_EQ(scanner.tellg(), 39);
//     ASSERT_EQ(scanner.getNext(), "adipiscing");
//     ASSERT_EQ(scanner.tellg(), 50);
//     ASSERT_EQ(scanner.getNext(), "elit.");
//     ASSERT_EQ(scanner.tellg(), 56);
//     ASSERT_EQ(scanner.getNext(), "Vivamus");
//     ASSERT_EQ(scanner.tellg(), 64);
//     ASSERT_EQ(scanner.getNext(), "id");
//     ASSERT_EQ(scanner.tellg(), 67);
// }

// TEST(fscanner, tellg_getNextHard) {
//     scanpp::fscanner scanner("tests/fscanner/files/500loremipsum.txt");
//     std::ifstream stream("tests/fscanner/files/500loremipsum.txt");

//     ASSERT_EQ(scanner.size(), 500);

//     std::string buffer;
//     buffer.resize(500);

//     stream.read(buffer.data(), 500);
//     buffer.resize(stream.gcount());

//     std::vector<std::string> tokens = split(buffer);

//     ASSERT_EQ(scanner.tellg(), 0);
//     ASSERT_EQ(scanner.getFirst(), "Lorem");
//     ASSERT_EQ(scanner.tellg(), 5);

//     size_t curPos = 5;

//     for (size_t i = 1; i < tokens.size(); i++) {
//         ASSERT_EQ(scanner.getNext(), tokens[i]);
//         curPos += tokens[i].size() + 1; // +1 because the scanner moves past the token's actual end by 1 character
//         ASSERT_EQ(scanner.tellg(), curPos);
//     }
// }

// TEST(fscanner, seekg) {
//     scanpp::fscanner scanner("tests/fscanner/files/4112loremipsum.txt");
//     std::ifstream stream("tests/fscanner/files/4112loremipsum.txt");

//     std::string buffer;
//     buffer.resize(4112);

//     stream.read(buffer.data(), 4112);
//     buffer.resize(stream.gcount());

//     ASSERT_EQ(scanner.getNext(), "Lorem");
//     ASSERT_EQ(scanner.tellg(), 5);
    
//     scanner.seekg(2000, std::ios::cur); //seeking into the after buffer
//     ASSERT_EQ(scanner.tellg(), 2005);

//     // std::cout << "MAMEEMAMOW" << std::endl;
//     // std::cout << std::string(buffer.begin() + 2005, buffer.end()) << std::endl;
//     ASSERT_EQ(scanner.getNext(), "maximus.");

//     scanner.seekg(2500, std::ios::beg); //seeking within the same buffer
//     ASSERT_EQ(scanner.tellg(), 2500);

//     // std::cout << std::string(buffer.begin() + 2500, buffer.end()) << std::endl;
//     ASSERT_EQ(scanner.getNext(), "faucibus");

//     scanner.seekg(1200, std::ios::beg); //seeking into the before buffer
//     ASSERT_EQ(scanner.tellg(), 1200);

//     // std::cout << std::string(buffer.begin() + 1200, buffer.begin() + 2005) << std::endl;
//     ASSERT_EQ(scanner.getNext(), "tellus");

//     // std::cout << std::string(buffer.begin(), buffer.begin() + 981) << std::endl;
//     std::cout << "SEEKING TO 981" << std::endl;
//     scanner.seekg(981, std::ios::beg); //seek onto the edge of the before buffer
//     ASSERT_EQ(scanner.getNext(), "malesuada");
// }