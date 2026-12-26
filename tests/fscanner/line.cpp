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
    std::ifstream stream("tests/fscanner/files/4112loremipsum.txt", std::ios::ate);
    scanpp::sscanner scanner;
    std::string str;
    // std::string line;

    str.resize(stream.tellg());
    stream.seekg(0);
    stream.read(str.data(), str.size());
    scanner.swap(str);

    ASSERT_EQ(scanner.getNextLine(), "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Vestibulum aliquet eros varius finibus mattis. Nulla at felis eros. Duis vitae rutrum dolor, vel posuere eros. Integer sit amet erat accumsan, porttitor orci ac, elementum urna. Mauris fermentum, est vitae tempor tristique, elit risus elementum felis, vel mollis dui lacus vel ipsum. Praesent feugiat enim erat, vel malesuada metus molestie tristique. Duis cursus dui iaculis ligula malesuada faucibus. Fusce mi lorem, faucibus vel ultrices ut, sollicitudin eu eros. Morbi vitae aliquam ligula, at scelerisque lorem.");
    std::cout << scanner.tellg() << std::endl;
    std::cout << "\"" << str[(size_t)scanner.tellg() - 1] << "\"" << std::endl;
    std::cout << "\"" << str[scanner.tellg()] << "\"" << std::endl;
    std::cout << "\"" << str[(size_t)scanner.tellg() + 1] << "\"" << std::endl;
    ASSERT_EQ(scanner.getNextLine(), "");

    // for (size_t i = 0; i < str.size(); i++) {
    //     if (str[i] == '\r') {
    //         std::cout << "\\r";
    //     } else if (str[i] == '\n') {
    //         std::cout << "\\n";
    //     } else {
    //         std::cout << str[i];
    //     }
    // }

    // std::cout << std::endl;

    // std::filesystem::directory_iterator iter("tests/fscanner/files");
    // for (const auto& file : iter) {
    //     if (file.path().extension() == ".txt") {
    //         stream.close();
    //         stream.clear();
    //         stream.open(file.path());
    //         stream.seekg(0, std::ios::end);
    //         str.resize(stream.tellg());
    //         stream.seekg(0);
    //         stream.read(str.data(), str.size());
    //         // scanner.swap(str);
    //         // stream.seekg(0);

    //         // while (std::getline(stream, line)) {
    //         //     EXPECT_EQ(scanner.getNextLine(), line);
    //         // }

    //         for (size_t i = 0; i < str.size(); i++) {
    //             if (str[i] == '\r') {
    //                 std::cout << "\\r";
    //             } else if (str[i] == '\n') {
    //                 std::cout << "\\n";
    //             } else {
    //                 std::cout << str[i];
    //             }
    //         }

    //         std::cout << std::endl;
    //     }
    // }


}