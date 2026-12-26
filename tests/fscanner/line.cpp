#include <testpp/testpp.hpp>
#include <iostream>
#include "../split.hpp"

#include "../../include/fscanner2.hpp"

TEST(fscanner, getNextLine) {
    std::ifstream stream;
    scanpp::fscanner scanner;
    std::string line;

    std::filesystem::directory_iterator iter("tests/fscanner/files");

    for (const auto& file : iter) {
        if (file.path().extension() == ".txt") {
            stream.close();
            stream.clear();
            stream.open(file.path());
            scanner.swap(file.path());

            while (std::getline(stream, line)) {
                EXPECT_EQ(scanner.getNextLine(), line);
            }
            EXPECT_EQ(scanner.getNextLine(), "");
        }
    }
}

// TEST(fscanner, getPrevLine) {
//     std::ifstream stream;
//     scanpp::fscanner scanner;
//     std::string line;
//     std::vector<std::string> lines;

//     std::filesystem::directory_iterator iter("tests/fscanner/files");

//     for (const auto& file : iter) {
//         if (file.path().extension() == ".txt") {
//             stream.close();
//             stream.clear();
//             stream.open(file.path());
//             scanner.swap(file.path());
//             scanner.seekg(0, std::ios::end);

//             while (std::getline(stream, line)) {
//                 lines.push_back(line);
//             }
//             std::reverse(lines.begin(), lines.end());
            
//             for (const auto& l : lines) {
//                 EXPECT_EQ(scanner.getPrevLine(), l);
//             }
//         }
//     }
// }

TEST(fscanner, getPrevLine) {
    // std::ifstream stream("tests/fscanner/files/chaoticbuffering.txt");
    // scanpp::fscanner scanner("tests/fscanner/files/chaoticbuffering.txt");
    // scanner.seekg(0, std::ios::end);
    // std::string line;
    // line.resize(scanner.size());
    // stream.read(line.data(), scanner.size());

    // std::vector<std::string> lines = newline_split(line);
    // std::reverse(lines.begin(), lines.end());

    // for (const auto& l : lines) {
    //     EXPECT_EQ(scanner.getPrevLine(), l);
    // }


    std::ifstream stream;
    scanpp::fscanner scanner;

    std::filesystem::directory_iterator iter("tests/fscanner/files");

    for (const auto& file : iter) {
        if (file.path().extension() == ".txt") {
            stream.close();
            stream.clear();
            stream.open(file.path());
            scanner.swap(file.path());
            scanner.seekg(0, std::ios::end);
            // std::cout << scanner.size() << std::endl;

            std::string line;
            line.resize(scanner.size());
            stream.read(line.data(), line.size());
            std::vector<std::string> lines = newline_split(line);
            std::reverse(lines.begin(), lines.end());
            
            for (const auto& l : lines) {
                EXPECT_EQ(scanner.getPrevLine(), l);
            }
        }
    }
}