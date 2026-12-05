#include <testpp/testpp.hpp>
#include "split.hpp"
#include <iostream>

#include "../../include/fscanner.hpp"


// TEST(fscanner, getNext_500Char) {
//     scanpp::fscanner scanner("tests/fscanner/files/500loremipsum.txt");
//     std::ifstream stream("tests/fscanner/files/500loremipsum.txt");

//     std::vector<std::string> tokens;

//     std::string buffer;
//     buffer.resize(500);
//     std::string token;

//     stream.read(buffer.data(), 500);

//     std::stringstream stringstream(buffer);

//     while(std::getline(stringstream, token, ' '))
//     {
//         tokens.push_back(token);
//     }

//     for (const auto& t : tokens) {
//         ASSERT_EQ(scanner.getNext(), t);
//     }
// }

TEST(fscanner, getNext_1026Char) {
    scanpp::fscanner scanner("tests/fscanner/files/1026buffer.txt");
    std::ifstream stream("tests/fscanner/files/1026buffer.txt");

    std::string buffer;
    buffer.resize(1500);
    std::string token;

    stream.read(buffer.data(), 1026);
    buffer.resize(stream.gcount());

    std::vector<std::string> tokens = split(buffer);
    
    ASSERT_SIZE(tokens, 1);

    std::string str = scanner.getNext();

    ASSERT_STR_EQ(str, tokens[0]);
}
