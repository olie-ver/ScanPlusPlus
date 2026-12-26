#include <testpp/testpp.hpp>
#include <iostream>

#include "../../include/fscanner2.hpp"
#include "../../include/sscanner.hpp"

// TEST(fscanner, getNextLine) {
//     std::ifstream stream;
//     scanpp::fscanner scanner;
//     std::string line;

//     std::filesystem::directory_iterator iter("tests/fscanner/files");

//     for (const auto& file : iter) {
//         if (file.path().extension() == ".txt") {
//             stream.close();
//             stream.clear();
//             stream.open(file.path());
//             scanner.swap(file.path());

//             while (std::getline(stream, line)) {
//                 EXPECT_EQ(scanner.getNextLine(), line);
//             }
//         }
//     }
// }

TEST(sscanner, getNextLine) {
    std::ifstream stream;
    scanpp::sscanner scanner;
    std::string str;
    std::string line;

    std::filesystem::directory_iterator iter("tests/fscanner/files");
    for (const auto& file : iter) {
        if (file.path().extension() == ".txt") {
            stream.close();
            stream.clear();
            stream.open(file.path());
            stream.seekg(0, std::ios::end);
            str.resize(stream.tellg());
            stream.seekg(0);
            stream.read(str.data(), str.size());
            scanner.swap(str);
            stream.seekg(0);

            while (std::getline(stream, line)) {
                EXPECT_EQ(scanner.getNextLine(), line);
            }
        }
    }
}