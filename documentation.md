# Scan++: A Bidirectional Scanner Library for C++

Scan++ is a bidirectional scanner library for C++, written in C++20. It has three different variants:
string scanners (sscanners), input scanners (iscanners), and file scanners (fscanners). It comes with a **scanner**
concept so that all three can be passed to functions and methods that require a scanner.

## AI Disclosure

None of the code in this library is AI generated. ChatGPT was used early on in the project to write getNextLine() and getPrevLine()
in the sscanner, however, this code has been completely replaced because the code ChatGPT wrote was terrible. Google Gemini introduced 
me to the CRTP pattern used in this library for compile-time inheritance, however, it did not write any of the actual code. It just suggested 
that pattern and showed me how it works. This documentation was not AI-generated, which is apparent because I'm not good at documenting 
things.

## How to Use

Scan++ is a header-only library, so only the header needs to be included. There are 4 different headers available to include:
`scanner.hpp` is used as an umbrella header giving you access to definitions of all three scanner types.
`sscanner.hpp` is used for the sscanner definitions.
`iscanner.hpp` is used for the iscanner definitions.
`fscanner.hpp` is used for the fscanner definitions.

```
//If using the installed library
#include <scanpp/scanner.hpp>
#include <scanpp/sscanner.hpp>
#include <scanpp/iscanner.hpp>
#include <scanpp/fscanner.hpp>

//If using as an internal dependency
#include "../path/to/include/scanner.hpp"
#include "../path/to/include/sscanner.hpp"
#include "../path/to/include/iscanner.hpp"
#include "../path/to/include/fscanner.hpp"
```

## Reading Direction

Because the scanners are bidirectional, they keep track of which direction they are currently reading in. 
By default they are set to read in the forwards direction (start to end), but methods with the words "getPrev"
set the reading direction backwards. Likewise, methods with the words "getNext" set the reading direction to forwards.
Reading forwards and backwards does not conflict with each other, ie, getting the previous something, then getting the next
something will not return the same thing twice. This makes the tellg() method slightly deceptive if you plan on changing the
reading direction over and over as it tells you the scanner's position given the reading direction.

When switching reading directions, the direction of where the next read happens depends on the minimum cursor position of 
the last read and the maximum cursor position of the last read. When going from forwards to backwards reading, the next read 
will be from the minimum cursor position of the last read. When going from backwards to forwards, the next read will be from 
the max cursor position of the last read.

## Utility Methods

Each scanner has some utility methods.

### seekg(std::streampos pos)

This method is for seeking to an absolute position inside the scanner's buffer boundaries. 
When given an input that would be outside of the scanner's bounds, the resulting position is 
clamped between 0 and the scanner's size.

```
#include <scanpp/scanner.hpp>

{
    scanpp::sscanner scanner("123456789");
    scanner.seekg(10000); // results in the position to be the scanner's size
    scanner.seekg(-1000); // results in the position to be 0
}
```

### seekg(std::streamoff off, std::ios::seekdir dir)

This method is for seeking to a relative position inside the scanner's buffer boundaries.
When given an input that would be outside of the scanner's bounds, the resulting position is 
clamped between 0 and the scanner's size.

```
#include <scanpp/scanner.hpp>

{
    scanpp::sscanner scanner("123456789");
    scanner.seekg(0, std::ios::end); // results in the position to be the scanner's size
    scanner.seekg(0, std::ios::beg); // results in the position to be 0
    scanner.seekg(5, std::ios::cur); //results in the position to be 5 more than the current position
}
```

### std::streampos tellg()

This method is for telling you where the cursor is inside the scanner. The cursor represents the "next" character in the 
scanner. E.g., a cursor position of 0 means that the scanner is "before" the 0th character in the buffer, a position of 
10 means that the scanner is "before" the 10th character in the buffer, etc. 

buffer = "abcdefg"; | => cursor
scanner.tellg() = 0 => |abcdefg
scanner.tellg() = 1 => a|bcdefg
scanner.tellg() = 2 => ab|cdefg
scanner.tellg() = 3 => abc|defg
scanner.tellg() = 4 => abcd|efg
scanner.tellg() = 5 => abcde|fg
scanner.tellg() = 6 => abcdef|g
scanner.tellg() = 7 => abcdefg|

Note: That because the scanner supports bidirectional reading, scanner.tellg() tells you the position of where the scanner ended up
after the most previous read. It does not tell you where the next read will take place (because of the bidirectionalness).

### size_t size() const

This method tells you the maximum position of the scanner's bounds. For sscanners, this is the size of the passed in string,
for iscanners, this is the size of how much has been read in, for fscanners, this is the file size.

## Byte Methods

Each scanner has some methods for reading bytes from the buffer.

### bool hasNextByte()

Checks if the scanner has a next byte to consume. If the reading direction is forward, it will check that the current position
isn't at the end of the buffer, and if not, it will check that the maximum cursor position isn't at the end of the buffer.

### bool hasPrevByte()

Checks if the scanner has previous byte to consume. If the reading direction is forward it will check that the minimum cursor 
position isn't at 0, and if not, it will check that the current position isn't at 0.

### std::byte peekNextByte()

Gets the next byte in the buffer without modifying the cursor position. Returns a byte of all 0's (std::byte{0}) if there is 
no byte left. When the reading direction is forward, the next byte is the byte at scanner.tellg(). When the reading direction is 
backwards, the next byte is the byte at the maximum cursor position.

### std::byte peekPrevByte()

Gets the previous byte in the buffer without modifying the cursor position. Returns a byte of all 0's (std::byte{0}) if there is 
no byte left. When the reading direction is forward, the previous byte is the byte at the minimum cursor position. When the reading
direction is backwards, the next byte is the byte at scanner.tellg().

### std::byte getNextByte()

Gets the next byte in the buffer. Returns a byte of all 0's (std::byte{0}) if there is 
no byte left. When the reading direction is forward, the next byte is the byte at scanner.tellg(). When the reading direction is 
backwards, the next byte is the byte at the maximum cursor position.

### std::byte getPrevByte()

Gets the previous byte in the buffer. Returns a byte of all 0's (std::byte{0}) if there is 
no byte left. When the reading direction is forward, the previous byte is the byte at the minimum cursor position. When the reading
direction is backwards, the next byte is the byte at scanner.tellg().

### Code Example: Token

```
{
    scanpp::sscanner scanner("Hello World");
    scanner.hasNextByte(); // true
    scanner.hasPrevByte(); // false

    scanner.peekNextByte(); // std::byte{'H'}
    scanner.peekPrevByte(); // std::byte{0}

    scanner.getNextByte(); // std::byte{'H'}
    scanner.peekPrevByte(); // std::byte{0}

    scanner.getNextByte(); // std::byte{'e'}
    scanner.peekPrevByte(); // std::byte{'H'}

    scanner.getNextByte(); // std::byte{'l'}
    scanner.getPrevByte(); // std::byte{'e'}

    scanner.getNextByte(); // std::byte{'l'}
    scanner.getNextByte(); // std::byte{'l'}
    scanner.getNextByte(); // std::byte{'o'}
    scanner.peekPrevByte(); // std::byte{'l'}

    scanner.seekg(-1, std::ios::end);
    scanner.hasNextByte(); // true
    scanner.getNextByte(); // std::byte{'d'}
    scanner.hasNextByte(); // false
}
```

## Token Methods

Each scanner has methods to read tokens from the buffer. It should be noted that when the scanner's cursor position is 
in between a token's boundaries, when requesting the next or previous token, it will return the whole token rather than the 
part before/after the cursor. 

E.g.

"ReallyLo|ngWord" => getNext(), getPrev() returns "ReallyLongWord", and the minimum and maximum cursor boundaries are adjusted 
to be at the token's non-whitespace bounds

### bool hasNext()

Returns true if the scanner has a next token in the buffer and false otherwise.

### bool hasPrev()

Returns true if the scanner has a previous token in the buffer and false otherwise.

### std::string peekNext()

Gets the next token in the buffer without modifying the cursor position. Returns the empty string if there is no next token.

### std::string peekPrev()

Gets the previous token in the buffer without modifying the cursor position. Returns the empty string if there is no previous token.

### std::string peekNext()

Gets the next token in the buffer. Returns the empty string if there is no next token.

### std::string peekPrev()

Gets the previous token in the buffer. Returns the empty string if there is no previous token.

### Code Examples

```
{
    scanpp::sscanner scanner("One token. Two tokens!");
    scanner.hasNext(); // true;
    scanner.hasPrev(); // false

    scanner.peekNext(); // "One"
    scanner.peekPrev(); // ""

    scanner.getNext(); // "One"
    scanner.hasPrev(); // false

    scanner.getNext(); // "token."
    scanner.getPrev(); // "One"
    scanner.getNext(); // "token."

    scanner.getNext(); // "Two"
    scanner.getNext(); // "tokens!"
    
    scanner.hasNext(); // false
    scanner.hasPrev(); // "Two"
    scanner.getNext(); // "tokens!"
    scanner.getNext(); // ""
    scanner.getPrev(); // "tokens!"

    scanner.getPrev(); // "Two"
    scanner.peekPrev(); // "tokens."
    scanner.peekNext(); // "tokens!"
}
```

### Code Example: Token-Byte Interaction

```
{
    scanpp::sscanner scanner("One tokens. Two tokens!");
    scanner.getNextByte(); // std::byte{'O'}
    scanner.getNextByte(); // std::byte{'n'}
    scanner.getNext(); // "One"
    scanner.getNextByte(); // std::byte{' '}
    scanner.getNextByte(); // std::byte{'t'}
    scanner.getPrev(); // "tokens."

    scanner.getNext(); // "Two"
    scanner.getPrevByte(); // std::byte{' '}
}
```

As seen from the interactions, the next/previous bytes after getting a token is immediately after the non-whitespace characters of the 
read token. 

## Line Methods

Each scanner has methods for reading lines from the buffer. They handle both CRLF ("\r\n") and regular LF ("\n") delimiters. It does 
not consider a delimiter of CR ("\r") as a line ending. A line is considered to end after the next LF delimiter. Ie, "\nLine\n" is 
two lines. One of just "\n" and the other of "Line\n". However, each method removes any CR and LF characters at the end of the returned line.

It should be noted that when the scanner's cursor position is 
in between a token's boundaries, when requesting the next or previous token, it will return the whole token rather than the 
part before/after the cursor. 

E.g.

"This is all| one line\r\n" => getNextLine(), getPrevLine() returns "This is all one lie", and the minimum and maximum cursor boundaries are
adjusted to be at the line's boundaries, which are the first non-CRLF character and after the line delimiter, if present.


### bool hasNextLine()

Returns true if there is another line in the buffer. Returns false otherwise.

### bool hasPrevLine()

Returns false if there is a previous line in the buffer. Returns false otherwise.

### std::string peekNextLine()

Returns the next line if there is one without modifying the cursor position. If there is not a next line, it returns the empty string.
It also returns the empty string for when it encounters an empty line.

### std::string peekPrevLine()

Returns the previous line if there is one without modifying the cursor position. If there is not a previous line, it returns the empty string.
It also returns the empty string for when it encounters an empty line.

### std::string getNextLine()

Returns the next line if there is one. If there is not a next line, it returns the empty string.
It also returns the empty string for when it encounters an empty line.

### std::string getPrevLine()

Returns the previous line if there is one. If there is not a previous line, it returns the empty string.
It also returns the empty string for when it encounters an empty line.

### Code Examples

```
{
    scanpp::sscanner scanner("Line one\r\n\n\r\nLine four\r\n");

    scanner.hasNextLine(); // true
    scanner.hasPrevLine(); // false

    scanner.peekNextLine(); // "Line one"
    scanner.peekPrevLine(); // ""
    scanner.getNextLine(); // "Line one"
    scanner.hasPrevLine(); // false
    scanner.peekPrevLine(); // ""

    scanner.getNextLine(); // ""
    scanner.peekPrevLine(); // "Line one"
    scanner.getNextLine(); // ""
    scanner.getNextLine(); // "Line four"
    scanner.peekPrevLine(); // ""
    
    scanner.hasNextLine(); // false
}
```

### Code Example: Token-Line Interaction

```
{
    scanpp::sscanner scanner("Line One\nLine Two\r\n\nLine Four);

    scanner.getNext(); // "Line"
    scanner.getNext(); // "One"
    scanner.getNextLine(); // "Line Two"

    scanner.seekg(0);

    scanner.getNext(); // "Line"
    scanner.getNext(); // "One"
    scanner.getPrevLine(); // "Line One"

    scanner.getNextLine(); // "Line Two"
    scanner.getNext(); // "Line"
    scanner.getPrevLine(); // ""
    scanner.getPrevLine(); // "Line Two"
}
```

From the code example, we see that the next/previous token after getting a line is the first token of the next non-empty line 
or the last token of the previous non-empty line respectively.

### Code Example: Byte-Line Interaction

```
{
    scanpp::sscanner scanner("Line One\r\nLine Two\r\n\nLine Four);

    scanner.getNextLine(); // "Line One"
    scanner.getNextByte(); // std::byte{'L'}

    scanner.getNextLine(); // "Line Two"
    scanner.getPrevByte(); // std::byte{'\n'}
}
```

From this example, we see that the next byte relative to a line is the character after the line delimiter, if there is one, 
and that the previous byte relative to a line is the character before the first character in the line, if there is one.

## Value Methods

Each scanner has methods to check if the next token is of a certain type and to retrieve that token as that type.

### bool nextIs\<T\>(size_t base = 0)

Interprets the next token as the type T. T must be a fundamental C++ type, which are:
1. char/signed char/unsigned char
2. bool
3. short/signed short/unsigned short
4. int/signed int/unsigned int
5. long/signed long/unsigned long
6. long long/signed long long/unsigned long long
7. float
8. double
9. long double

It will try to parse the next token using the passed in base. For types that do not have bases, such as bools and floats, 
this parameter will do nothing.

For bools, it will interpret "t", "f", "true", "false", and any case combination ("tRuE", "FALSE", etc.) as bools, 
as well as regular numbers as bools.

### bool prevIs\<T\>(size_t base = 0)

Interprets the previous token as the type T. T must be a fundamental C++ type, which are:
1. char/signed char/unsigned char
2. bool
3. short/signed short/unsigned short
4. int/signed int/unsigned int
5. long/signed long/unsigned long
6. long long/signed long long/unsigned long long
7. float
8. double
9. long double

It will try to parse the previous token using the passed in base. For types that do not have bases, such as bools and floats, 
this parameter will do nothing.

For bools, it will interpret "t", "f", "true", "false", and any case combination ("tRuE", "FALSE", etc.) as bools, 
as well as regular numbers as bools.

### std::optional\<T\> getNextAs\<T\>(size_t base = 0)

Interprets the next token as the type T. T must be a fundamental C++ type, which are:
1. char/signed char/unsigned char
2. bool
3. short/signed short/unsigned short
4. int/signed int/unsigned int
5. long/signed long/unsigned long
6. long long/signed long long/unsigned long long
7. float
8. double
9. long double

It will try to parse the next token using the passed in base. For types that do not have bases, such as bools and floats, 
this parameter will do nothing. It will return an optional that contains the value, if it was able to parse it as that value
with that base.

For bools, it will interpret "t", "f", "true", "false", and any case combination ("tRuE", "FALSE", etc.) as bools, 
as well as regular numbers as bools.

### std::optional\<T\> getPrevAs\<T\>(size_t base = 0)

Interprets the previous token as the type T. T must be a fundamental C++ type, which are:
1. char/signed char/unsigned char
2. bool
3. short/signed short/unsigned short
4. int/signed int/unsigned int
5. long/signed long/unsigned long
6. long long/signed long long/unsigned long long
7. float
8. double
9. long double

It will try to parse the previous token using the passed in base. For types that do not have bases, such as bools and floats, 
this parameter will do nothing. It will return an optional that contains the value, if it was able to parse it as that value
with that base.

For bools, it will interpret "t", "f", "true", "false", and any case combination ("tRuE", "FALSE", etc.) as bools, 
as well as regular numbers as bools.

## Constructors

### sscanner(std::string_view view)

Constructs an sscanner from the string_view

### sscanner()

Constructs an empty sscanner

### iscanner(std::istream& stream)

Constructs an iscanner from the passed in istream. The iscanner holds a reference to the passed in istream,
and as such, the original istream should not be destroyed or modified, in conjunction with usage with the istream.

### fscanner(std::filesystem::path path)

Constructs an fscanner from the path

### fscanner()

Constructs an empty fscanner

## Special Methods

Some scanner types have methods that other scanners do not have. They are documented below.

### sscanner::swap(std::string_view view)

Clears the sscanner's buffer and swaps it with the new string_view's contents and resets the sscanner's state.
In essence, it is like constructing a new sscanner from a different string_view, except this method reuses the current sscanner.

### fscanner::swap(std::filesystem::path path)

Clears the fscanner's buffer and fstream and swaps it with the new path and resets the fscanner's state. In essence, 
it is like constructing a new fscanner from a different path, except this method reuses the current fscanner.