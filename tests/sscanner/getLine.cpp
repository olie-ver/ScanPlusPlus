// #include <testpp/testpp.hpp>

// #include "../../include/sscanner.hpp"

// TEST(sscanner, getNextLine) {
//     std::string str = "Hi there\n How are you?\r\n";

//     scanpp::sscanner scanner(str);

//     scanner.hasNextLine();
//     // std::cout << "\"" << str[8] << "\"" << std::endl;
//     scanner.seekg(8);
//     scanner.hasNextLine();

//     std::cout << "\"" << str[22] << "\"" << std::endl;
//     std::cout << "\"" << str[23] << "\"" << std::endl;

//     std::cout << (str[22] == '\r') << std::endl;
//     std::cout << (str[23] == '\n') << std::endl;
// }