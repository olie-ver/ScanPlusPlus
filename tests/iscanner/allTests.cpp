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
    SEQ(iscanner, hasNext), //hasToken.hpp 10-11
    SEQ(iscanner, hasPrev), //hasToken.hpp 12
    SEQ(iscanner, getPrev), //getPrev.hpp 13-18
    SEQ(iscanner, getNext_PrevMix), //mixGet.hpp 19-23
    SEQ(iscanner, getPrev_NextMix), //mixGet.hpp 23-29
    SEQ(iscanner, getNextInMiddleOfToken), //utility.hpp 30-31
    SEQ(iscanner, getPrevInMiddleOfToken), //utility.hpp 32-33
    SEQ(iscanner, mixGetNextPrev_InMiddleOfToken), //utility.hpp 34-35
    SEQ(iscanner, peekNext), //peekToken.hpp 36-37
    SEQ(iscanner, peekPrev), //peekToken.hpp 38-44
    SEQ(iscanner, peekPrev_NextMix), //peekToken.hpp 44-49
    SEQ(iscanner, hasByte), //hasType.hpp 50-51
    SEQ(iscanner, hasBool), //hasType.hpp 51-61
    SEQ(iscanner, hasShort), //hasType.hpp 62-68
    SEQ(iscanner, hasUShort), //hasType.hpp 69-75
    SEQ(iscanner, hasInt), //hasType.hpp 76-81
    SEQ(iscanner, hasUInt), //hasType.hpp 82-87
    SEQ(iscanner, hasLong), //hasType.hpp 88-93
    SEQ(iscanner, hasULong), //hasType.hpp 94-99
    SEQ(iscanner, hasFloat), //hasType.hpp 100-104
    SEQ(iscanner, hasDouble), //hasType.hpp 105-109
    SEQ(iscanner, hasLongDouble), //hasType.hpp 110-114
    SEQ(iscanner, getByte), //getType.hpp 115-116
    SEQ(iscanner, getBool), //getType.hpp 117-126
    SEQ(iscanner, getShort), //getType.hpp 127-133
    SEQ(iscanner, getUShort), //getType.hpp 134-140
    SEQ(iscanner, getInt), //getType.hpp 141-146
    SEQ(iscanner, getUInt), //getType.hpp 147-152
    SEQ(iscanner, getLong), //getType.hpp 153-158
    SEQ(iscanner, getULong), //getType.hpp 159-164
    SEQ(iscanner, getFloat), //getType.hpp 165-169
    SEQ(iscanner, getDouble), //getType.hpp 170-174
    SEQ(iscanner, getLongDouble), //getType.hpp 175-179
    SEQ(iscanner, getNextLine), //getLine.hpp 180-181
    SEQ(iscanner, getPrevLine), //getLine.hpp 182-183
    SEQ(iscanner, mixGetLineToken), //getLine.hpp 184-185
    SEQ(iscanner, emptyLine), //getLine.hpp 186-190
);