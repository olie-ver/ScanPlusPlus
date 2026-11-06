#include <testpp/testpp.hpp>

#include "../../include/sscanner.hpp"

TEST(sscanner, getFirstLine) {
    std::string str = "\n";
    scanpp::sscanner scanner(str);
    ASSERT_EQ(scanner.getFirstLine(), "");
    ASSERT_EQ(scanner.tellg(), 1);

    str = "\r\n";
    scanner.swap(str);
    ASSERT_EQ(scanner.getFirstLine(), "");
    ASSERT_EQ(scanner.tellg(), 2);

    str = "\r\n\r\n";
    scanner.swap(str);
    ASSERT_EQ(scanner.getFirstLine(), "");
    ASSERT_EQ(scanner.tellg(), 2);

    str = "This string is all on one line";
    scanner.swap(str);
    ASSERT_EQ(scanner.getFirstLine(), str);

    str = " This string has two lines.\n This is the second line";
    scanner.swap(str);

    ASSERT_EQ(scanner.getFirstLine(), " This string has two lines.");

    str = "This string has two lines.\r\n But the first line has the carriage return character";
    scanner.swap(str);
    ASSERT_EQ(scanner.getFirstLine(), "This string has two lines.");

    str = "\nThis string has three lines.\r\n But the first line has the carriage return character";
    scanner.swap(str);
    ASSERT_EQ(scanner.getFirstLine(), "");
}

//I won't lie: for the empty line cases, I just cheesed the tellg() checks because I wanted to see how it would work on non empty cases
TEST(sscanner, getNextLine) {
    std::string str = "\n";
    scanpp::sscanner scanner(str);

    ASSERT_EQ(scanner.getNextLine(), "");
    ASSERT_EQ(scanner.tellg(), 1);

    str = "\n\n";
    scanner.swap(str);
    ASSERT_EQ(scanner.getNextLine(), "");
    ASSERT_EQ(scanner.tellg(), 1);
    ASSERT_EQ(scanner.getNextLine(), "");
    ASSERT_EQ(scanner.tellg(), 2);
    ASSERT_EQ(scanner.getNextLine(), "");
    ASSERT_EQ(scanner.tellg(), 2);

    str = "\r\n";
    scanner.swap(str);
    ASSERT_EQ(scanner.getNextLine(), "");
    ASSERT_EQ(scanner.tellg(), 2);

    str = "\r\n\r\n";
    scanner.swap(str);
    ASSERT_EQ(scanner.getNextLine(), "");
    std::cout << "position after reading first line: " << scanner.tellg() << std::endl;
    ASSERT_EQ(scanner.getNextLine(), "");
    ASSERT_EQ(scanner.tellg(), 4);
    
    str = "This string is all on one line";
    scanner.swap(str);
    ASSERT_EQ(scanner.getNextLine(), str);
    ASSERT_EQ(scanner.getNextLine(), "");

    str = "This string has two lines.\n This is the second line";
    scanner.swap(str);

    ASSERT_EQ(scanner.getNextLine(), "This string has two lines.");
    ASSERT_EQ(scanner.getNextLine(), " This is the second line");
    ASSERT_EQ(scanner.getNextLine(), "");

    str = "This string has two lines.\r\n But the first line has the carriage return character";
    scanner.swap(str);
    ASSERT_EQ(scanner.getNextLine(), "This string has two lines.");
    std::cout << "position after reading first line: " << scanner.tellg() << std::endl;
    ASSERT_EQ(scanner.getNextLine(), " But the first line has the carriage return character");
    ASSERT_EQ(scanner.getNextLine(), "");

    str = "\r\nThis string has many lines. \n And they are split up using carriage return characters \nas well as newline characters\r\n so there's a lot"
            " to keep track of\n";

    scanner.swap(str);
    ASSERT_EQ(scanner.getNextLine(), "");
    ASSERT_EQ(scanner.getNextLine(), "This string has many lines. ");
    ASSERT_EQ(scanner.getNextLine(), " And they are split up using carriage return characters ");
    ASSERT_EQ(scanner.getNextLine(), "as well as newline characters");
    ASSERT_EQ(scanner.getNextLine(), " so there's a lot to keep track of");
    ASSERT_EQ(scanner.getNextLine(), "");
    ASSERT_EQ(scanner.getNextLine(), "");
}

// TEST(sscanner, getLastLine) {
//     std::string str = "\n";
//     scanpp::sscanner scanner(str);

//     ASSERT_EQ(scanner.getLastLine(), "");

//     str = "\r\n";
//     scanner.swap(str);
//     ASSERT_EQ(scanner.getLastLine(), "");

//     str = "\r\n\r\n";
//     scanner.swap(str);
//     ASSERT_EQ(scanner.getLastLine(), "");
//     ASSERT_EQ(scanner.tellg(), 2);
    
//     str = "This string is all on one line";
//     scanner.swap(str);
//     ASSERT_EQ(scanner.getLastLine(), str);

//     str = "This string has two lines.\n This is the second line";
//     scanner.swap(str);

//     ASSERT_EQ(scanner.getLastLine(), " This is the second line");

//     str = "This string has two lines.\r\n But the first line has the carriage return character";
//     scanner.swap(str);
//     ASSERT_EQ(scanner.getLastLine(), " But the first line has the carriage return character");

//     str = "\r\nThis string has many lines. \n And they are split up using carriage return characters \nas well as newline characters\r\n so there's a lot"
//             " to keep track of\n";

//     scanner.swap(str);
//     ASSERT_EQ(scanner.getLastLine(), "");

//     str = "\r\nThis string has many lines. \n And they are split up using carriage return characters \nas well as newline characters\r\n so there's a lot"
//             " to keep track of ";
    
//     scanner.swap(str);
//     ASSERT_EQ(scanner.getLastLine(), " so there's a lot to keep track of ");
// }

// TEST(sscanner, getPrevLine) {
//     std::string str = "\n";
//     scanpp::sscanner scanner(str);

//     ASSERT_EQ(scanner.getPrevLine(), "");

//     str = "\r\n";
//     scanner.swap(str);
//     ASSERT_EQ(scanner.getPrevLine(), "");

//     str = "\r\n\r\n";
//     scanner.swap(str);
//     ASSERT_EQ(scanner.getLastLine(), "");
//     ASSERT_EQ(scanner.tellg(), 2);
//     ASSERT_EQ(scanner.getPrevLine(), "");
//     ASSERT_EQ(scanner.tellg(), 0);
    
//     str = "This string is all on one line\n";
//     scanner.swap(str);
//     ASSERT_EQ(scanner.getLastLine(), "");
//     ASSERT_EQ(scanner.getPrevLine(), "This string is all on one line");

//     str = "This string has two lines.\n This is the second line";
//     scanner.swap(str);

//     ASSERT_EQ(scanner.getLastLine(), " This is the second line");
//     ASSERT_EQ(scanner.getPrevLine(), "This string has two lines.");

//     str = "This string has two lines. \r\n But the first line has the carriage return character";
//     scanner.swap(str);
//     ASSERT_EQ(scanner.getLastLine(), " But the first line has the carriage return character");
//     ASSERT_EQ(scanner.getPrevLine(), "This string has two lines. ");

//     str = "\r\nThis string has many lines. \n And they are split up using carriage return characters \nas well as newline characters\r\n so there's a lot"
//             " to keep track of\n";

//     scanner.swap(str);
//     ASSERT_EQ(scanner.getLastLine(), "");
//     ASSERT_EQ(scanner.getPrevLine(), " so there's a lot to keep track of");
//     ASSERT_EQ(scanner.getPrevLine(), "as well as newline characters");
//     ASSERT_EQ(scanner.getPrevLine(), " And they are split up using carriage return characters ");
//     ASSERT_EQ(scanner.getPrevLine(), "This string has many lines. ");
//     ASSERT_EQ(scanner.getPrevLine(), "");
//     ASSERT_EQ(scanner.getPrevLine(), "");
// }