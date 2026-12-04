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
#include "getLine.hpp"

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
    SEQ(iscanner, hasShort), //hasType.hpp
    SEQ(iscanner, hasUShort), //hasType.hpp
    SEQ(iscanner, hasInt), //hasType.hpp
    SEQ(iscanner, hasUInt), //hasType.hpp
    SEQ(iscanner, hasLong), //hasType.hpp
    SEQ(iscanner, hasULong), //hasType.hpp
    SEQ(iscanner, hasFloat), //hasType.hpp
    SEQ(iscanner, hasDouble), //hasType.hpp
    SEQ(iscanner, hasLongDouble), //hasType.hpp
    SEQ(iscanner, getChar), //getType.hpp
    SEQ(iscanner, getBool), //getType.hpp
    SEQ(iscanner, getShort), //getType.hpp
    SEQ(iscanner, getUShort), //getType.hpp
    SEQ(iscanner, getInt), //getType.hpp
    SEQ(iscanner, getUInt), //getType.hpp
    SEQ(iscanner, getLong), //getType.hpp
    SEQ(iscanner, getULong), //getType.hpp
    SEQ(iscanner, getFloat), //getType.hpp
    SEQ(iscanner, getDouble), //getType.hpp
    SEQ(iscanner, getLongDouble), //getType.hpp
    SEQ(iscanner, getNextLine), //getLine.hpp
    SEQ(iscanner, getFirstLine), //getLine.hpp
    SEQ(iscanner, getLastLine), //getLine.hpp
    SEQ(iscanner, getPrevLine), //getLine.hpp
    SEQ(iscanner, mixGetLineToken), //getLine.hpp
    SEQ(iscanner, emptyLine), //getLine.hpp
);