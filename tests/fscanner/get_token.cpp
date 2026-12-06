#include <testpp/testpp.hpp>
#include "split.hpp"
#include <iostream>

#include "../../include/fscanner.hpp"

TEST(fscanner, getNext_500Char) {
    scanpp::fscanner scanner("tests/fscanner/files/500loremipsum.txt");
    std::ifstream stream("tests/fscanner/files/500loremipsum.txt");

    std::vector<std::string> tokens;

    std::string buffer;
    buffer.resize(500);
    std::string token;

    stream.read(buffer.data(), 500);

    std::stringstream stringstream(buffer);

    while(std::getline(stringstream, token, ' '))
    {
        tokens.push_back(token);
    }

    for (const auto& t : tokens) {
        ASSERT_EQ(scanner.getNext(), t);
    }

    ASSERT_EQ(scanner.getNext(), "");
}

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

    ASSERT_EQ(str, tokens[0]);

    ASSERT_EQ(scanner.getNext(), "");
}

TEST(fscanner, 2048whitespace_txt) {
    scanpp::fscanner scanner("tests/fscanner/files/2048whitespace.txt");

    ASSERT_EQ(scanner.getNext(), "");
}

TEST(fscanner, chaoticbuffer_txt) {
    scanpp::fscanner scanner("tests/fscanner/files/chaoticbuffering.txt");

    std::ifstream stream("tests/fscanner/files/chaoticbuffering.txt");

    std::string buffer;
    buffer.resize(2000);
    std::string token;

    stream.read(buffer.data(), 2000);
    buffer.resize(stream.gcount());

    std::vector<std::string> tokens = split(buffer);
    
    ASSERT_SIZE(tokens, 7);

    for (const auto& t : tokens) {
        std::string next = scanner.getNext();
        // std::cout << "GOT NEXT: " << next << std::endl << std::endl;
        ASSERT_EQ(next, t);
    }

    ASSERT_EQ(scanner.getNext(), "");
}

TEST(fscanner, oneLongWord) {
    //onelongword.txt should contain the letter 'a' 1986 times
    scanpp::fscanner scanner("tests/fscanner/files/onelongword.txt");
    ASSERT_EQ(scanner.getNext(), std::string(1986, 'a'));
}

TEST(fscanner, oneReallyLongWord) {
    //onereallylongword.txt should contain the letter 'a' 5958 times
    scanpp::fscanner scanner("tests/fscanner/files/onereallylongword.txt");
    ASSERT_EQ(scanner.getNext(), std::string(5958, 'a'));
}