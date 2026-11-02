#include <testpp/testpp.hpp>

#include "../include/scanner.hpp"

TEST(scanner, constructor) {
    scanpp::scanner scanner{"tests/files/2048whitespace.txt"};

    ASSERT_EQ(scanner.size(), 2048);

    scanpp::scanner scanner2{"tests/files/500loremipsum.txt"};

    ASSERT_EQ(scanner2.size(), 500);
}

TEST(scanner, handlesWhiteSpace) {
    scanpp::scanner scanner{"tests/files/2048whitespace.txt"};
    ASSERT_STR_EMT(scanner.getNext());

    scanpp::scanner scanner2{"tests/files/1026buffer.txt"};
    ASSERT_STR_EQ(scanner2.getNext(), "hi");

    scanpp::scanner scanner3{"tests/files/chaoticbuffering.txt"};
    ASSERT_STR_EQ(scanner3.getNext(), "cuckoo");
    ASSERT_STR_EQ(scanner3.getNext(), "hi");
    ASSERT_STR_EQ(scanner3.getNext(), "wazzup");
    ASSERT_STR_EQ(scanner3.getNext(), "hehehehe");
    ASSERT_STR_EQ(scanner3.getNext(), "pookie");
    ASSERT_STR_EQ(scanner3.getNext(), "random");
    ASSERT_STR_EQ(scanner3.getNext(), "word");
}

TEST(scanner, readsWholeFile) {
    scanpp::scanner scanner{"tests/files/chaoticbuffering.txt"};
    std::vector<std::string> chaoticbuffering = {"cuckoo", "hi", "wazzup", "hehehehe", "pookie", "random", "word"};
    for (const auto& token : chaoticbuffering) {
        ASSERT_STR_EQ(scanner.getNext(), token);
    }

    scanpp::scanner scanner2{"tests/files/500loremipsum.txt"};

    std::string loremipsum;
    loremipsum.resize(500);
    std::ifstream file("tests/files/500loremipsum.txt");
    file.read(loremipsum.data(), 500);
    ASSERT_EQ(file.gcount(), 500);

    std::istringstream buffer(loremipsum);
    std::vector<std::string> ret((std::istream_iterator<std::string>(buffer)), std::istream_iterator<std::string>());

    for (const auto& token : ret) {
        ASSERT_STR_EQ(scanner2.getNext(), token);
    }

    scanpp::scanner scanner3("tests/files/4096loremipsum.txt");
    loremipsum.resize(4096);
    std::ifstream file2("tests/files/4096loremipsum.txt");
    file2.read(loremipsum.data(), 4096);
    ASSERT_EQ(file2.gcount(), 4096);

    std::istringstream buffer2(loremipsum);
    std::vector<std::string> ret2((std::istream_iterator<std::string>(buffer2)), std::istream_iterator<std::string>());

    for (const auto& token : ret2) {
        ASSERT_STR_EQ(scanner3.getNext(), token);
    }
}