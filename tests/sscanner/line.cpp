#include <testpp/testpp.hpp>
#include <iostream>

#include "../../include/scanpp/sscanner.hpp"

TEST(sscanner, getNextLineEmpty) {
    std::string str = "";
    scanpp::sscanner scanner(str);

    EXPECT_EQ(scanner.getNextLine(), "");
    EXPECT_EQ(scanner.tellg(), 0);

    str = "\n";
    scanner.swap(str);
    EXPECT_EQ(scanner.getNextLine(), "");
    EXPECT_EQ(scanner.tellg(), 1);

    str = "\n\n";
    scanner.swap(str);
    EXPECT_EQ(scanner.getNextLine(), "");
    EXPECT_EQ(scanner.tellg(), 1);
    EXPECT_EQ(scanner.getNextLine(), "");
    EXPECT_EQ(scanner.tellg(), 2);

    str = "\n\n\n";
    scanner.swap(str);
    EXPECT_EQ(scanner.getNextLine(), "");
    EXPECT_EQ(scanner.tellg(), 1);
    EXPECT_EQ(scanner.getNextLine(), "");
    EXPECT_EQ(scanner.tellg(), 2);
    EXPECT_EQ(scanner.getNextLine(), "");
    EXPECT_EQ(scanner.tellg(), 3);

    str = "\r\n";
    scanner.swap(str);
    EXPECT_EQ(scanner.getNextLine(), "");
    EXPECT_EQ(scanner.tellg(), 2);

    str = "\r\n\r\n";
    scanner.swap(str);
    EXPECT_EQ(scanner.getNextLine(), "");
    EXPECT_EQ(scanner.tellg(), 2);
    EXPECT_EQ(scanner.getNextLine(), "");
    EXPECT_EQ(scanner.tellg(), 4);

    str = "\r\n\r\n\r\n";
    scanner.swap(str);
    EXPECT_EQ(scanner.getNextLine(), "");
    EXPECT_EQ(scanner.tellg(), 2);
    EXPECT_EQ(scanner.getNextLine(), "");
    EXPECT_EQ(scanner.tellg(), 4);
    EXPECT_EQ(scanner.getNextLine(), "");
    EXPECT_EQ(scanner.tellg(), 6);

    str = "\n\r\n";
    scanner.swap(str);
    EXPECT_EQ(scanner.getNextLine(), "");
    EXPECT_EQ(scanner.tellg(), 1);
    EXPECT_EQ(scanner.getNextLine(), "");
    EXPECT_EQ(scanner.tellg(), 3);

    str = "\r\n\n";
    scanner.swap(str);
    EXPECT_EQ(scanner.getNextLine(), "");
    EXPECT_EQ(scanner.tellg(), 2);
    EXPECT_EQ(scanner.getNextLine(), "");
    EXPECT_EQ(scanner.tellg(), 3);
}

TEST(sscanner, getNextLine) {
    std::string str = "Oh hi Rarity, what can I do for you?";
    scanpp::sscanner scanner(str);

    EXPECT_EQ(scanner.getNextLine(), str);
    EXPECT_EQ(scanner.tellg(), scanner.size());

    str = "Oh hi Rarity, what can I do for you?\r\n";
    scanner.swap(str);
    EXPECT_EQ(scanner.getNextLine(), "Oh hi Rarity, what can I do for you?");
    EXPECT_EQ(scanner.tellg(), scanner.size());

    str = "\nPonyville is in trouble again";
    scanner.swap(str);
    EXPECT_EQ(scanner.getNextLine(), "");
    EXPECT_EQ(scanner.tellg(), 1);
    EXPECT_EQ(scanner.getNextLine(), "Ponyville is in trouble again");
    EXPECT_EQ(scanner.tellg(), str.size());

    str = "\r\n Princess Twilight Sparkle \n";
    scanner.swap(str);
    EXPECT_EQ(scanner.getNextLine(), "");
    EXPECT_EQ(scanner.tellg(), 2);
    EXPECT_EQ(scanner.getNextLine(), " Princess Twilight Sparkle ");
    EXPECT_EQ(scanner.tellg(), str.size());

    str = "You might think it's cringe for me to be a brony\nHowever, MLP G4 is such a good show\r\n#notsponsored\n";
    scanner.swap(str);
    EXPECT_EQ(scanner.getNextLine(), "You might think it's cringe for me to be a brony");
    EXPECT_EQ(scanner.getNextLine(), "However, MLP G4 is such a good show");
    EXPECT_EQ(scanner.getNextLine(), "#notsponsored");

    str = "I was testing out the fscanner\n\nAnd I found this exact bug";
    scanner.swap(str);
    EXPECT_EQ(scanner.getNextLine(), "I was testing out the fscanner");
    EXPECT_EQ(scanner.getNextLine(), "");
    EXPECT_EQ(scanner.getNextLine(), "And I found this exact bug");
}

TEST(sscanner, getPrevLineEmpty) {
    std::string str = "";
    scanpp::sscanner scanner(str);
    
    EXPECT_EQ(scanner.getPrevLine(), "");
    scanner.seekg(0, std::ios::end);
    EXPECT_EQ(scanner.getPrevLine(), "");

    str = "\n";
    scanner.swap(str);
    scanner.seekg(0, std::ios::end);
    EXPECT_EQ(scanner.getPrevLine(), "");
    EXPECT_EQ(scanner.tellg(), 0);

    str = "\n\n";
    scanner.swap(str);
    scanner.seekg(0, std::ios::end);
    EXPECT_EQ(scanner.tellg(), 2);
    EXPECT_EQ(scanner.getPrevLine(), "");
    EXPECT_EQ(scanner.tellg(), 1);
    EXPECT_EQ(scanner.getPrevLine(), "");
    EXPECT_EQ(scanner.tellg(), 0);

    str = "\n\n\n";
    scanner.swap(str);
    scanner.seekg(0, std::ios::end);
    EXPECT_EQ(scanner.tellg(), 3);
    EXPECT_EQ(scanner.getPrevLine(), "");
    EXPECT_EQ(scanner.tellg(), 2);
    EXPECT_EQ(scanner.getPrevLine(), "");
    EXPECT_EQ(scanner.tellg(), 1);
    EXPECT_EQ(scanner.getPrevLine(), "");
    EXPECT_EQ(scanner.tellg(), 0);

    str = "\r\n";
    scanner.swap(str);
    scanner.seekg(0, std::ios::end);
    EXPECT_EQ(scanner.getPrevLine(), "");
    EXPECT_EQ(scanner.tellg(), 0);

    str = "\r\n\r\n";
    scanner.swap(str);
    scanner.seekg(0, std::ios::end);
    EXPECT_EQ(scanner.getPrevLine(), "");
    EXPECT_EQ(scanner.tellg(), 2);
    EXPECT_EQ(scanner.getPrevLine(), "");
    EXPECT_EQ(scanner.tellg(), 0);

    str = "\r\n\r\n\r\n";
    scanner.swap(str);
    scanner.seekg(0, std::ios::end);
    EXPECT_EQ(scanner.getPrevLine(), "");
    EXPECT_EQ(scanner.tellg(), 4);
    EXPECT_EQ(scanner.getPrevLine(), "");
    EXPECT_EQ(scanner.tellg(), 2);
    EXPECT_EQ(scanner.getPrevLine(), "");
    EXPECT_EQ(scanner.tellg(), 0);

    str = "\n\r\n";
    scanner.swap(str);
    scanner.seekg(0, std::ios::end);
    EXPECT_EQ(scanner.getPrevLine(), "");
    EXPECT_EQ(scanner.tellg(), 1);
    EXPECT_EQ(scanner.getPrevLine(), "");
    EXPECT_EQ(scanner.tellg(), 0);

    str = "\r\n\n";
    scanner.swap(str);
    scanner.seekg(0, std::ios::end);
    EXPECT_EQ(scanner.getPrevLine(), "");
    EXPECT_EQ(scanner.tellg(), 2);
    EXPECT_EQ(scanner.getPrevLine(), "");
    EXPECT_EQ(scanner.tellg(), 0);
}

TEST(sscanner, getPrevLine) {
    std::string str = "Hello\n\nWorld";
    scanpp::sscanner scanner(str);

    scanner.seekg(0, std::ios::end);
    EXPECT_EQ(scanner.getPrevLine(), "World");
    EXPECT_EQ(scanner.getPrevLine(), "");
    EXPECT_EQ(scanner.getPrevLine(), "Hello");

    str = "Oh hi Rarity, what can I do for you?\n";
    scanner.swap(str);

    scanner.seekg(0, std::ios::end);
    EXPECT_EQ(scanner.getPrevLine(), "Oh hi Rarity, what can I do for you?");
    EXPECT_EQ(scanner.tellg(), 0);

    str = "Oh hi Rarity, what can I do for you?\r\n";
    scanner.swap(str);
    scanner.seekg(0, std::ios::end);
    EXPECT_EQ(scanner.getPrevLine(), "Oh hi Rarity, what can I do for you?");
    EXPECT_EQ(scanner.tellg(), 0);

    str = "\nPonyville is in trouble again";
    scanner.swap(str);
    scanner.seekg(0, std::ios::end);
    EXPECT_EQ(scanner.getPrevLine(), "Ponyville is in trouble again");
    EXPECT_EQ(scanner.tellg(), 1);
    EXPECT_EQ(scanner.getPrevLine(), "");
    EXPECT_EQ(scanner.tellg(), 0);

    str = "\r\n Princess Twilight Sparkle \n";
    scanner.swap(str);
    scanner.seekg(0, std::ios::end);
    EXPECT_EQ(scanner.getPrevLine(), " Princess Twilight Sparkle ");
    EXPECT_EQ(scanner.tellg(), 2);
    EXPECT_EQ(scanner.getPrevLine(), "");
    EXPECT_EQ(scanner.tellg(), 0);

    str = "You might think it's cringe for me to be a brony\nHowever, MLP G4 is such a good show\r\n#notsponsored\n";
    scanner.swap(str);
    scanner.seekg(0, std::ios::end);
    EXPECT_EQ(scanner.getPrevLine(), "#notsponsored");
    EXPECT_EQ(scanner.getPrevLine(), "However, MLP G4 is such a good show");
    EXPECT_EQ(scanner.getPrevLine(), "You might think it's cringe for me to be a brony");
}

TEST(sscanner, mixGetLine) {
    std::string str = "\r\n This string has multiple lines \n a \r\n I hope these tests pass\r\n Because this library is killing me\n";
    scanpp::sscanner scanner(str);
    EXPECT_EQ(scanner.tellg(), 0);

    EXPECT_EQ(scanner.getNextLine(), "");
    EXPECT_EQ(scanner.tellg(), 2);
    EXPECT_EQ(scanner.getNextLine(), " This string has multiple lines ");
    EXPECT_EQ(scanner.getPrevLine(), "");
    EXPECT_EQ(scanner.tellg(), 0);
    EXPECT_EQ(scanner.getPrevLine(), "");
    EXPECT_EQ(scanner.tellg(), 0);
    EXPECT_EQ(scanner.getNextLine(), "");
    EXPECT_EQ(scanner.getNextLine(), " This string has multiple lines ");
    EXPECT_EQ(scanner.getNextLine(), " a ");
    EXPECT_EQ(scanner.getNextLine(), " I hope these tests pass");
    EXPECT_EQ(scanner.getPrevLine(), " a ");
    EXPECT_EQ(scanner.getPrevLine(), " This string has multiple lines ");

    scanner.seekg(0, std::ios::end);
    EXPECT_EQ(scanner.getPrevLine(), " Because this library is killing me");
    EXPECT_EQ(scanner.getNextLine(), "");
    EXPECT_EQ(scanner.getPrevLine(), " Because this library is killing me");
    std::cout << "WOOP1" << std::endl;
    EXPECT_EQ(scanner.getPrevLine(), " I hope these tests pass");
    std::cout << "WOOP2" << std::endl;
    EXPECT_EQ(scanner.getNextLine(), " Because this library is killing me");
}