#include <testpp/testpp.hpp>

#include "utility.hpp"
#include "getNext.hpp"
#include "hasToken.hpp"
#include "getPrev.hpp"
#include "mixGet.hpp"
#include "getFirstLast.hpp"
#include "peekToken.hpp"
#include "hasType.hpp"
#include "getType.hpp"

S_TEST(
    SEQ(iscanner, getNext), //getNext.hpp
    SEQ(iscanner, getNext_seekToBeginning), //getNext.hpp
    SEQ(iscanner, seekg), //utility.hpp
    SEQ(iscanner, clear), //utility.hpp
    SEQ(iscanner, hasNext), //hasToken.hpp
    SEQ(iscanner, hasPrev), //hasToken.hpp
    SEQ(iscanner, getPrev), //getPrev.hpp
    SEQ(iscanner, getNext_PrevMix), //mixGet.hpp
    SEQ(iscanner, getPrev_NextMix), //mixGet.hpp
    SEQ(iscanner, getNextInMiddleOfToken), //utility.hpp
    SEQ(iscanner, getPrevInMiddleOfToken), //utility.hpp
    SEQ(iscanner, mixGetNextPrev_InMiddleOfToken), //utility.hpp
    SEQ(iscanner, getFirst), //getFirstLast.hpp
    SEQ(iscanner, getLast), //getFirstLast.hpp
    SEQ(iscanner, peekFirst), //peekToken.hpp
    SEQ(iscanner, peekNext), //peekToken.hpp
    SEQ(iscanner, peekLast), //peekToken.hpp
    SEQ(iscanner, peekPrev), //peekToken.hpp
    SEQ(iscanner, peekPrev_NextMix), //peekToken.hpp
    SEQ(iscanner, hasChar), //hasType.hpp
    SEQ(iscanner, hasBool), //hasType.hpp
    SEQ(iscanner, hasShort), //hasType.cpp
    SEQ(iscanner, hasUShort), //hasType.cpp
    SEQ(iscanner, hasInt), //hasType.cpp
    SEQ(iscanner, hasUInt), //hasType.cpp
    SEQ(iscanner, hasLong), //hasType.cpp
    SEQ(iscanner, hasULong), //hasType.cpp
    SEQ(iscanner, hasFloat), //hasType.cpp
    SEQ(iscanner, hasDouble), //hasType.cpp
    SEQ(iscanner, hasLongDouble), //hasType.cpp
    SEQ(iscanner, getChar), //getType.hpp
    SEQ(iscanner, getBool), //getType.hpp
    SEQ(iscanner, getShort), //getType.cpp
    SEQ(iscanner, getUShort), //getType.cpp
    SEQ(iscanner, getInt), //getType.cpp
    SEQ(iscanner, getUInt), //getType.cpp
    SEQ(iscanner, getLong), //getType.cpp
    SEQ(iscanner, getULong), //getType.cpp
    SEQ(iscanner, getFloat), //getType.cpp
    SEQ(iscanner, getDouble), //getType.cpp
    SEQ(iscanner, getLongDouble), //getType.cpp
);