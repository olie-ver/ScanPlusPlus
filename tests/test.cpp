#include <testpp/testpp.hpp>
#include <iostream>
#include <iostream>

TEST(test, cin) {
    std::string str;
    std::cin >> str;
    std::cout << "\"" << str << "\"" << std::endl;
}