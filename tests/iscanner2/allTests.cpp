#include <testpp/testpp.hpp>

#include "utility.hpp"
#include "getNext.hpp"
#include "hasToken.hpp"
#include "getPrev.hpp"
#include "mixGet.hpp"
#include "peekToken.hpp"
#include "hasType.hpp"
#include "getType.hpp"
#include "getLine.hpp"

S_TEST(
    SEQ(iscanner, getNext), //getNext.hpp 1-3
    SEQ(iscanner, getNext_seekToBeginning), //getNext.hpp 1-3
    SEQ(iscanner, seekg), //utility.hpp 4-6
    SEQ(iscanner, clear), //utility.hpp 7-9
    SEQ(iscanner, hasNext), //hasToken.hpp 10
    SEQ(iscanner, hasPrev), //hasToken.hpp 11
    SEQ(iscanner, getPrev), //getPrev.hpp 12-17
    SEQ(iscanner, getNext_PrevMix), //mixGet.hpp 18-22
    SEQ(iscanner, getPrev_NextMix), //mixGet.hpp 22-28
    SEQ(iscanner, getNextInMiddleOfToken), //utility.hpp 29-30
    SEQ(iscanner, getPrevInMiddleOfToken), //utility.hpp 31-32
    SEQ(iscanner, mixGetNextPrev_InMiddleOfToken), //utility.hpp 33-34
    SEQ(iscanner, peekNext), //peekToken.hpp 35-36
    SEQ(iscanner, peekPrev), //peekToken.hpp 37-42
    SEQ(iscanner, peekPrev_NextMix), //peekToken.hpp 43-48
    SEQ(iscanner, hasByte), //hasType.hpp 49-50
    SEQ(iscanner, hasBool), //hasType.hpp 50-60
    SEQ(iscanner, hasShort), //hasType.hpp 61-67
    SEQ(iscanner, hasUShort), //hasType.hpp 68-74
    SEQ(iscanner, hasInt), //hasType.hpp 75-80
    SEQ(iscanner, hasUInt), //hasType.hpp 81-86
    SEQ(iscanner, hasLong), //hasType.hpp 87-92
    SEQ(iscanner, hasULong), //hasType.hpp 93-98
    SEQ(iscanner, hasFloat), //hasType.hpp 99-103
    SEQ(iscanner, hasDouble), //hasType.hpp 104-108
    SEQ(iscanner, hasLongDouble), //hasType.hpp 109-113
    SEQ(iscanner, getByte), //getType.hpp 114-115
    SEQ(iscanner, getBool), //getType.hpp 116-125
    SEQ(iscanner, getShort), //getType.hpp 126-132
    SEQ(iscanner, getUShort), //getType.hpp 133-139
    SEQ(iscanner, getInt), //getType.hpp 140-145
    SEQ(iscanner, getUInt), //getType.hpp 146-151
    SEQ(iscanner, getLong), //getType.hpp 152-157
    SEQ(iscanner, getULong), //getType.hpp 158-163
    SEQ(iscanner, getFloat), //getType.hpp 164-168
    SEQ(iscanner, getDouble), //getType.hpp 169-173
    SEQ(iscanner, getLongDouble), //getType.hpp 174-178
    SEQ(iscanner, getNextLine), //getLine.hpp 179-180
    SEQ(iscanner, getPrevLine), //getLine.hpp 181-182
    SEQ(iscanner, mixGetLineToken), //getLine.hpp 183-184
    SEQ(iscanner, emptyLine), //getLine.hpp 185-189
);