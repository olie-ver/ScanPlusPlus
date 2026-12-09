#include <testpp/testpp.hpp>
#include "split.hpp"
#include <iostream>

#include "../../include/fscanner.hpp"

TEST(fscanner, getFirst) {
    scanpp::fscanner scanner("tests/fscanner/files/500loremipsum.txt");
    ASSERT_EQ(scanner.getFirst(), "Lorem");

    scanner.swap("tests/fscanner/files/1026buffer.txt");
    ASSERT_EQ(scanner.getFirst(), "hi");

    scanner.swap("tests/fscanner/files/2048whitespace.txt");
    ASSERT_EQ(scanner.getFirst(), "");

    scanner.swap("tests/fscanner/files/4112loremipsum.txt");
    ASSERT_EQ(scanner.getFirst(), "Lorem");

    scanner.swap("tests/fscanner/files/chaoticbuffering.txt");
    ASSERT_EQ(scanner.getFirst(), "cuckoo");

    scanner.swap("tests/fscanner/files/onelongword.txt");
    ASSERT_EQ(scanner.getFirst(), std::string(1986, 'a'));

    scanner.swap("tests/fscanner/files/onereallylongword.txt");
    ASSERT_EQ(scanner.getFirst(), std::string(5958, 'a'));
}

TEST(fscanner, getFirst_seekg) {
    scanpp::fscanner scanner("tests/fscanner/files/onereallylongword.txt");
    scanner.seekg(2000);

    ASSERT_EQ(scanner.getFirst(), std::string(5958, 'a'));
}

TEST(fscanner, getNext_500Char) {
    scanpp::fscanner scanner("tests/fscanner/files/500loremipsum.txt");
    std::ifstream stream("tests/fscanner/files/500loremipsum.txt");

    std::string buffer;
    buffer.resize(500);
    std::string token;

    stream.read(buffer.data(), 500);

    std::vector<std::string> tokens = split(buffer);

    for (const auto& t : tokens) {
        // std::string str = scanner.getNext();
        // if (str != t) {
        //     std::cout << str.size() << std::endl;
        //     std::cout << t.size() << std::endl;

        //     ASSERT_EQ(str, t);
        // } else {
        //     ASSERT_EQ(str, t);
        // }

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

TEST(fscanner, getNext_2048whitespace_txt) {
    scanpp::fscanner scanner("tests/fscanner/files/2048whitespace.txt");

    ASSERT_EQ(scanner.getNext(), "");
}

TEST(fscanner, getNext_chaoticbuffer_txt) {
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

TEST(fscanner, getNext_oneLongWord) {
    //onelongword.txt should contain the letter 'a' 1986 times
    scanpp::fscanner scanner("tests/fscanner/files/onelongword.txt");
    ASSERT_EQ(scanner.getNext(), std::string(1986, 'a'));
}

TEST(fscanner, getNext_oneReallyLongWord) {
    //onereallylongword.txt should contain the letter 'a' 5958 times
    scanpp::fscanner scanner("tests/fscanner/files/onereallylongword.txt");
    ASSERT_EQ(scanner.getNext(), std::string(5958, 'a'));
}

TEST(fscanner, getNext_largeWhitespaceCenter) {
    scanpp::fscanner scanner("tests/fscanner/files/largewhitespacecenter.txt");
    scanner.seekg(20, std::ios::beg);

    ASSERT_EQ(scanner.getNext(), "ipsum");
}

TEST(fscanner, getNext_OneCharTokens) {
    scanpp::fscanner scanner("tests/fscanner/files/alphabet.txt");
    std::ifstream stream("tests/fscanner/files/alphabet.txt");

    std::string str;
    str.resize(100);
    stream.read(str.data(), 100);
    str.resize(stream.gcount());

    std::vector<std::string> letters = split(str);

    for (const auto& t : letters) {
        ASSERT_EQ(scanner.getNext(), t);
    }
}

// TEST(fscanner, getLast) {
//     scanpp::fscanner scanner("tests/fscanner/files/500loremipsum.txt");

//     ASSERT_EQ(scanner.getLast(), "dui.");

//     scanner.swap("tests/fscanner/files/2048whitespace.txt");
//     scanner.seekg(1024, std::ios::beg);

//     ASSERT_EQ(scanner.getLast(), "");

//     scanner.swap("tests/fscanner/files/1026buffer.txt");
//     ASSERT_EQ(scanner.getLast(), "hi");

//     scanner.swap("tests/fscanner/files/chaoticbuffering.txt");
//     ASSERT_EQ(scanner.getLast(), "word");

//     scanner.swap("tests/fscanner/files/4112loremipsum.txt");
//     scanner.seekg(0, std::ios::end);
//     ASSERT_EQ(scanner.getLast(), "velit.");

//     scanner.swap("tests/fscanner/files/onelongword.txt");
//     ASSERT_EQ(scanner.getLast(), std::string(1986, 'a'));

//     scanner.swap("tests/fscanner/files/onereallylongword.txt");
//     scanner.seekg(5900, std::ios::beg);
//     ASSERT_EQ(scanner.getLast(), std::string(5958, 'a'));
// }

// TEST(fscanner, getLast_getFirstAgree) {
//     scanpp::fscanner scanner("tests/fscanner/files/onelongword.txt");
//     ASSERT_EQ(scanner.getLast(), scanner.getFirst());

//     scanner.swap("tests/fscanner/files/onereallylongword.txt");
//     scanner.seekg(5900, std::ios::beg);
//     std::string last = scanner.getLast();
//     scanner.seekg(5900, std::ios::beg);
//     std::string first = scanner.getFirst();
//     ASSERT_EQ(last, first);
// }

// TEST(fscanner, getPrev_500loremipsum) {
//     scanpp::fscanner scanner("tests/fscanner/files/500loremipsum.txt");
//     std::ifstream stream("tests/fscanner/files/500loremipsum.txt");

//     std::string buffer;
//     buffer.resize(500);
//     stream.read(buffer.data(), 500);
//     std::vector<std::string> tokens = split(buffer);

//     ASSERT_EQ(scanner.getPrev(), "");
//     ASSERT_EQ(scanner.getLast(), "dui.");

//     for (size_t i = tokens.size() - 2; i != -1; i--) {
//         std::string token = scanner.getPrev();
//         std::cout << "GOT: " << token << std::endl;
//         ASSERT_EQ(token, tokens[i]);
//     }
// }

// TEST(fscanner, getPrev_1026buffer) {
//     scanpp::fscanner scanner("tests/fscanner/files/1026buffer.txt");

//     ASSERT_EQ(scanner.getPrev(), "");
//     ASSERT_EQ(scanner.getLast(), "hi");

//     ASSERT_EQ(scanner.getPrev(), "");
// }

// TEST(fscanner, getPrev_OneCharTokens) {
//     scanpp::fscanner scanner("tests/fscanner/files/alphabet.txt");
//     std::ifstream stream("tests/fscanner/files/alphabet.txt");

//     std::string str;
//     str.resize(100);
//     stream.read(str.data(), 100);
//     str.resize(stream.gcount());

//     std::vector<std::string> letters = split(str);
//     std::reverse(letters.begin(), letters.end());

//     scanner.seekg(0, std::ios::end);

//     for (const auto& t : letters) {
//         ASSERT_EQ(scanner.getPrev(), t);
//     }
// }

// TEST(fscanner, getPrev_4112loremipsum) {
//     scanpp::fscanner scanner("tests/fscanner/files/4112loremipsum.txt");
//     std::ifstream stream("tests/fscanner/files/4112loremipsum.txt");

//     std::string buffer;
//     buffer.resize(4112);
//     stream.read(buffer.data(), 4112);
//     std::vector<std::string> tokens = split(buffer);

//     ASSERT_EQ(scanner.getPrev(), "");
//     ASSERT_EQ(scanner.getLast(), "velit.");

//     for (size_t i = tokens.size() - 2; i != -1; i--) {
//         std::string token = scanner.getPrev();
//         std::cout << "GOT: " << token << std::endl;
//         ASSERT_EQ(token, tokens[i]);
//     }
// }