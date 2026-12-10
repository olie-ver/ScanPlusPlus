#include <testpp/testpp.hpp>

#include "../../include/sscanner.hpp"
#include <iostream>

TEST(sscanner, getFirstLine) {
    std::string str = "\n";
    scanpp::sscanner scanner(str);
    EXPECT_EQ(scanner.getFirstLine(), "");
    EXPECT_EQ(scanner.tellg(), 1);

    str = "\r\n";
    scanner.swap(str);
    EXPECT_EQ(scanner.getFirstLine(), "");
    EXPECT_EQ(scanner.tellg(), 2);

    str = "\r\n\r\n";
    scanner.swap(str);
    EXPECT_EQ(scanner.getFirstLine(), "");
    EXPECT_EQ(scanner.tellg(), 2);

    str = "This string is all on one line";
    scanner.swap(str);
    EXPECT_EQ(scanner.getFirstLine(), str);
    EXPECT_EQ(scanner.tellg(), str.size());

    str = " This string has two lines.\n This is the second line";

    scanner.swap(str);

    EXPECT_EQ(scanner.getFirstLine(), " This string has two lines.");
    EXPECT_EQ(scanner.tellg(), 28); //the next character should be pointed at the byte after the newline

    str = "This string has two lines.\r\n But the first line has the carriage return character";
    scanner.swap(str);
    EXPECT_EQ(scanner.getFirstLine(), "This string has two lines.");
    EXPECT_EQ(scanner.tellg(), 28);

    str = "\nThis string has three lines.\r\n But the first line has the carriage return character";
    scanner.swap(str);
    EXPECT_EQ(scanner.getFirstLine(), "");
    EXPECT_EQ(scanner.tellg(), 1);
}

TEST(sscanner, mixGetFirstLine_getNext_getNextByte) {
    std::string str = "This string has two lines.\r\n But the first line has the carriage return character";
    scanpp::sscanner scanner(str);

    EXPECT_EQ(scanner.getFirstLine(), "This string has two lines.");
}

// TEST(sscanner, getNextLine) {
//     std::string str = "\n";
//     scanpp::sscanner scanner(str);

//     EXPECT_EQ(scanner.getNextLine(), "");
//     EXPECT_EQ(scanner.tellg(), 1); 

//     str = "\n\n";
//     scanner.swap(str);
//     EXPECT_EQ(scanner.getNextLine(), "");
//     EXPECT_EQ(scanner.tellg(), 1);
//     EXPECT_EQ(scanner.getNextLine(), "");
//     EXPECT_EQ(scanner.tellg(), 2);
//     EXPECT_EQ(scanner.getNextLine(), "");
//     EXPECT_EQ(scanner.tellg(), 2);

//     str = "\r\n";
//     scanner.swap(str);
//     EXPECT_EQ(scanner.getNextLine(), "");
//     EXPECT_EQ(scanner.tellg(), 2);

//     str = "\r\n\r\n";
//     scanner.swap(str);
//     EXPECT_EQ(scanner.getNextLine(), "");
//     // std::cout << "position after reading first line: " << scanner.tellg() << std::endl;
//     EXPECT_EQ(scanner.getNextLine(), "");
//     EXPECT_EQ(scanner.tellg(), 4);
    
//     str = "This string is all on one line";
//     scanner.swap(str);
//     EXPECT_EQ(scanner.getNextLine(), str);
//     EXPECT_EQ(scanner.getNextLine(), "");

//     str = "This string has two lines.\n This is the second line";
//     scanner.swap(str);

//     EXPECT_EQ(scanner.getNextLine(), "This string has two lines.");
//     EXPECT_EQ(scanner.getNextLine(), " This is the second line");
//     EXPECT_EQ(scanner.getNextLine(), "");

//     str = "This string has two lines.\r\n But the first line has the carriage return character";
//     scanner.swap(str);
//     EXPECT_EQ(scanner.getNextLine(), "This string has two lines.");
//     // std::cout << "position after reading first line: " << scanner.tellg() << std::endl;
//     EXPECT_EQ(scanner.getNextLine(), " But the first line has the carriage return character");
//     EXPECT_EQ(scanner.getNextLine(), "");

//     str = "\r\nThis string has many lines. \n And they are split up using carriage return characters \nas well as newline characters\r\n so there's a lot"
//             " to keep track of\n";

//     scanner.swap(str);
//     EXPECT_EQ(scanner.getNextLine(), "");
//     EXPECT_EQ(scanner.getNextLine(), "This string has many lines. ");
//     EXPECT_EQ(scanner.getNextLine(), " And they are split up using carriage return characters ");
//     EXPECT_EQ(scanner.getNextLine(), "as well as newline characters");
//     EXPECT_EQ(scanner.getNextLine(), " so there's a lot to keep track of");
//     EXPECT_EQ(scanner.getNextLine(), "");
//     EXPECT_EQ(scanner.getNextLine(), "");
// }

// TEST(sscanner, getLastLine) {
//     std::string str = "\n";
//     scanpp::sscanner scanner(str);

//     EXPECT_EQ(scanner.getLastLine(), "");
//     EXPECT_EQ(scanner.tellg(), 0);

//     str = "\r\n";
//     scanner.swap(str);
//     EXPECT_EQ(scanner.getLastLine(), "");
//     EXPECT_EQ(scanner.tellg(), 0);

//     str = "\r\n\r\n";
//     scanner.swap(str);
//     EXPECT_EQ(scanner.getLastLine(), "");
//     EXPECT_EQ(scanner.tellg(), 2);
    
//     str = "This string is all on one line";
//     scanner.swap(str);
//     EXPECT_EQ(scanner.getLastLine(), str);

//     str = "This string has two lines.\n This is the second line";
//     scanner.swap(str);

//     EXPECT_EQ(scanner.getLastLine(), " This is the second line");

//     str = "This string has two lines.\r\n But the first line has the carriage return character";
//     scanner.swap(str);
//     EXPECT_EQ(scanner.getLastLine(), " But the first line has the carriage return character");

//     str = "\r\nThis string has many lines. \n And they are split up using carriage return characters \nas well as newline characters\r\n so there's a lot"
//             " to keep track of\n";

//     scanner.swap(str);
//     EXPECT_EQ(scanner.getLastLine(), "");

//     str = "\r\nThis string has many lines. \n And they are split up using carriage return characters \nas well as newline characters\r\n so there's a lot"
//             " to keep track of ";
    
//     scanner.swap(str);
//     EXPECT_EQ(scanner.getLastLine(), " so there's a lot to keep track of ");
// }

// TEST(sscanner, getPrevLine) {
//     std::string str = "\n";
//     scanpp::sscanner scanner(str);

//     EXPECT_EQ(scanner.getPrevLine(), "");
//     EXPECT_EQ(scanner.tellg(), 0);
//     EXPECT_EQ(scanner.getLastLine(), "");
//     EXPECT_EQ(scanner.getPrevLine(), "");
//     EXPECT_EQ(scanner.tellg(), 0);

//     str = "\r\n";
//     scanner.swap(str);
//     EXPECT_EQ(scanner.getLastLine(), "");
//     EXPECT_EQ(scanner.getPrevLine(), "");
//     EXPECT_EQ(scanner.tellg(), 0);

//     str = "\r\n\r\n";
//     scanner.swap(str);
//     EXPECT_EQ(scanner.getLastLine(), "");
//     EXPECT_EQ(scanner.tellg(), 2);
//     EXPECT_EQ(scanner.getPrevLine(), "");
//     EXPECT_EQ(scanner.tellg(), 0);
    
//     str = "This string is all on one line\n";
//     scanner.swap(str);
//     EXPECT_EQ(scanner.getLastLine(), "");
//     EXPECT_EQ(scanner.getPrevLine(), "This string is all on one line");

//     str = "This string has two lines.\n This is the second line";
//     scanner.swap(str);

//     EXPECT_EQ(scanner.getLastLine(), " This is the second line");
//     EXPECT_EQ(scanner.getPrevLine(), "This string has two lines.");

//     str = "This string has two lines. \r\n But the first line has the carriage return character";
//     scanner.swap(str);
//     EXPECT_EQ(scanner.getLastLine(), " But the first line has the carriage return character");
//     EXPECT_EQ(scanner.getPrevLine(), "This string has two lines. ");

//     str = "\r\nThis string has many lines. \n And they are split up using carriage return characters \nas well as newline characters\r\n so there's a lot"
//             " to keep track of\n";

//     scanner.swap(str);
//     EXPECT_EQ(scanner.getLastLine(), "");
//     EXPECT_EQ(scanner.getPrevLine(), " so there's a lot to keep track of");
//     EXPECT_EQ(scanner.getPrevLine(), "as well as newline characters");
//     EXPECT_EQ(scanner.getPrevLine(), " And they are split up using carriage return characters ");
//     EXPECT_EQ(scanner.getPrevLine(), "This string has many lines. ");
//     EXPECT_EQ(scanner.getPrevLine(), "");
//     EXPECT_EQ(scanner.getPrevLine(), "");
// }

// TEST(sscanner, mixFirstLine_NextLine) {
//     std::string str = "\n";
//     scanpp::sscanner scanner(str);

//     EXPECT_EQ(scanner.getFirstLine(), "");
//     EXPECT_EQ(scanner.tellg(), 1);

//     str = "\n\n";
//     scanner.swap(str);
//     EXPECT_EQ(scanner.getFirstLine(), "");
//     EXPECT_EQ(scanner.tellg(), 1);
//     EXPECT_EQ(scanner.getNextLine(), "");
//     EXPECT_EQ(scanner.tellg(), 2);
//     EXPECT_EQ(scanner.getNextLine(), "");
//     EXPECT_EQ(scanner.tellg(), 2);

//     str = "\r\n";
//     scanner.swap(str);
//     EXPECT_EQ(scanner.getNextLine(), "");
//     EXPECT_EQ(scanner.tellg(), 2);

//     str = "\r\n\r\n";
//     scanner.swap(str);
//     EXPECT_EQ(scanner.getFirstLine(), "");
//     // std::cout << "position after reading first line: " << scanner.tellg() << std::endl;
//     EXPECT_EQ(scanner.getNextLine(), "");
//     EXPECT_EQ(scanner.tellg(), 4);
    
//     str = "This string is all on one line";
//     scanner.swap(str);
//     EXPECT_EQ(scanner.getFirstLine(), str);
//     EXPECT_EQ(scanner.getNextLine(), "");

//     str = "This string has two lines.\n This is the second line";
//     scanner.swap(str);

//     EXPECT_EQ(scanner.getFirstLine(), "This string has two lines.");
//     EXPECT_EQ(scanner.getNextLine(), " This is the second line");
//     EXPECT_EQ(scanner.getNextLine(), "");

//     str = "This string has two lines.\r\n But the first line has the carriage return character";
//     scanner.swap(str);
//     EXPECT_EQ(scanner.getFirstLine(), "This string has two lines.");
//     // std::cout << "position after reading first line: " << scanner.tellg() << std::endl;
//     EXPECT_EQ(scanner.getNextLine(), " But the first line has the carriage return character");
//     EXPECT_EQ(scanner.getNextLine(), "");

//     str = "\r\nThis string has many lines. \n And they are split up using carriage return characters \nas well as newline characters\r\n so there's a lot"
//             " to keep track of\n";

//     scanner.swap(str);
//     EXPECT_EQ(scanner.getFirstLine(), "");
//     EXPECT_EQ(scanner.getNextLine(), "This string has many lines. ");
//     EXPECT_EQ(scanner.getNextLine(), " And they are split up using carriage return characters ");
//     EXPECT_EQ(scanner.getNextLine(), "as well as newline characters");
//     EXPECT_EQ(scanner.getNextLine(), " so there's a lot to keep track of");
//     EXPECT_EQ(scanner.getNextLine(), "");
//     EXPECT_EQ(scanner.getNextLine(), "");
// }

// TEST(sscanner, mixNextLine_PrevLine) {
//     std::string str = "\n";
//     scanpp::sscanner scanner(str);

//     EXPECT_EQ(scanner.getFirstLine(), "");
//     EXPECT_EQ(scanner.tellg(), 1);

//     str = "\n\n";
//     scanner.swap(str);
//     EXPECT_EQ(scanner.getNextLine(), "");
//     EXPECT_EQ(scanner.tellg(), 1);
//     EXPECT_EQ(scanner.getPrevLine(), "");
//     EXPECT_EQ(scanner.tellg(), 0);
//     EXPECT_EQ(scanner.getNextLine(), "");
//     EXPECT_EQ(scanner.tellg(), 1); 

//     str = "\r\n";
//     scanner.swap(str);
//     EXPECT_EQ(scanner.getNextLine(), "");
//     EXPECT_EQ(scanner.tellg(), 2);
//     EXPECT_EQ(scanner.getPrevLine(), "");
//     EXPECT_EQ(scanner.tellg(), 0);

//     str = "\r\n\r\n";
//     scanner.swap(str);
//     EXPECT_EQ(scanner.getNextLine(), "");
//     EXPECT_EQ(scanner.tellg(), 2);
//     EXPECT_EQ(scanner.getNextLine(), "");
//     EXPECT_EQ(scanner.tellg(), 4);
//     EXPECT_EQ(scanner.getPrevLine(), "");
//     EXPECT_EQ(scanner.tellg(), 2); 
    
//     str = "This string is all on one line";
//     scanner.swap(str);
//     EXPECT_EQ(scanner.getNextLine(), str);
//     EXPECT_EQ(scanner.getPrevLine(), "");

//     str = "This string has two lines.\n This is the second line";
//     scanner.swap(str);

//     EXPECT_EQ(scanner.getFirstLine(), "This string has two lines.");
//     EXPECT_EQ(scanner.getNextLine(), " This is the second line");
//     EXPECT_EQ(scanner.getPrevLine(), "This string has two lines.");

//     str = "This string has two lines.\r\n But the first line has the carriage return character";
//     scanner.swap(str);
//     EXPECT_EQ(scanner.getNextLine(), "This string has two lines.");
//     EXPECT_EQ(scanner.getPrevLine(), "");
//     EXPECT_EQ(scanner.getNextLine(), "This string has two lines.");

//     str = "\r\nThis string has many lines. \n And they are split up using carriage return characters \nas well as newline characters\r\n so there's a lot"
//             " to keep track of\n";

//     scanner.swap(str);
//     EXPECT_EQ(scanner.getLastLine(), "");
//     EXPECT_EQ(scanner.getPrevLine(), " so there's a lot to keep track of");
//     EXPECT_EQ(scanner.getPrevLine(), "as well as newline characters");
//     EXPECT_EQ(scanner.getNextLine(), " so there's a lot to keep track of"); 
// }

// TEST(sscanner, mixNextLine_PrevLine_CRLF) {
//     std::string str = "First\r\nSecond\r\nThird";
//     scanpp::sscanner scanner(str);

//     EXPECT_EQ(scanner.getFirstLine(), "First");
//     EXPECT_EQ(scanner.getNextLine(), "Second");
//     EXPECT_EQ(scanner.getPrevLine(), "First");
//     EXPECT_EQ(scanner.getNextLine(), "Second"); 
//     EXPECT_EQ(scanner.getNextLine(), "Third");
//     EXPECT_EQ(scanner.getPrevLine(), "Second");
//     EXPECT_EQ(scanner.getPrevLine(), "First");
// }

// TEST(sscanner, mixNextLine_PrevLine_SingleLine) {
//     std::string str = "Hello world";
//     scanpp::sscanner scanner(str);

//     EXPECT_EQ(scanner.getNextLine(), "Hello world");
//     EXPECT_EQ(scanner.getPrevLine(), "");
//     EXPECT_EQ(scanner.getNextLine(), "Hello world");
// }

// TEST(sscanner, mixNextLine_PrevLine_EmptyLines) {
//     std::string str = "First\n\nThird";
//     scanpp::sscanner scanner(str);

//     EXPECT_EQ(scanner.getFirstLine(), "First");
//     EXPECT_EQ(scanner.getNextLine(), "");
//     EXPECT_EQ(scanner.getPrevLine(), "First");
//     EXPECT_EQ(scanner.getNextLine(), "");
//     EXPECT_EQ(scanner.getNextLine(), "Third");
// }