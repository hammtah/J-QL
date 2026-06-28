//
// Created by taha on 11/28/25.
//

#ifndef JSON_PARSER_SCANNER_H
#define JSON_PARSER_SCANNER_H

#include <iostream>
#include <ostream>
#include <vector>
#include <cctype>
#include "../Error.h"
#include "Token.h"

class Scanner {
    std::string text; //Text to scan
    int start = 0;
    int current = 0;
    int line = 1;
    int column = 1;
    std::vector<Token> tokens;

    //Add token to recognized token list
    void addToken(TokenType _type, const std::string& _lexeme) ;
    //Check the end of file
    bool isEnd() const ;
    //Ignore spaces and increments line number
    void ignoreSpaces() ;
    void parseString();
    void parseNum();
    bool parseHexDigit(unsigned int& value);
    bool parseUnicodeEscape(std::string& out);
    static void appendUtf8(std::string& out, unsigned int codepoint);
    //Check if a keyword(true,false,null) has reached its end
    bool endsKeyword(const std::string& keyword) const;
    void scanToken();
    void error();
    char peek() const ;
    void advance(int i=1) ;
    void incrementColumn();

public:
    Scanner(std::string _text);
    void scanTokens();
    const std::vector<Token>& getTokens() const;
    void printTokens() ;
};
#endif //JSON_PARSER_SCANNER_H