#include <testpp/testpp.hpp>

#include "utility.hpp"
#include "getNext.hpp"

S_TEST(
    SEQ(iscanner, getNext), //getNext.hpp
    SEQ(iscanner, seekg), //utility.hpp
    SEQ(iscanner, getNext_seekToBeginning), //getNext.hpp
);