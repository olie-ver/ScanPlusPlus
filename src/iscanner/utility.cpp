#include "../../include/iscanner.hpp"

#include <iostream>

namespace scanpp {
    iscanner::iscanner(std::istream& stream) : stream(stream) {}

    std::string iscanner::getNext() {
        std::cout << "hi there\n";

        stream.get() >> buffer;

        std::cout << "From stream.get(): " << buffer << std::endl;
        return "";
    }
}