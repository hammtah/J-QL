//
// Created by taha on 12/18/25.
//

#ifndef JSON_PARSER_QUERYSCANNER_H
#define JSON_PARSER_QUERYSCANNER_H

#include <string>
#include <vector>
#include <cctype>
#include <iostream>
#include <stdexcept>
#include "QueryToken.h"
#include <iosfwd>

class QueryScanner {
    std::string text; // Text to scan
    size_t start = 0;
    size_t current = 0;
    int line = 1;
    int column = 1;
    std::vector<QueryToken> tokens;

    bool isEnd() const ;
    char peek() const ;
    char peekNext() const ;
    void incrementColumn() ;
    void advance(size_t i = 1) ;
    void addToken(QueryTokenType type, const std::string& lexeme) ;
    void error(const std::string& what) ;
    void ignoreSpaces();
    void parseString();
    void parseNumber();
    void parseIdentifier();
    void scanToken();
    bool lenient = false;

public:
    explicit QueryScanner(std::string _text);
    void scanTokens(bool allowIncomplete = false);
    const std::vector<QueryToken>& getTokens() const;
    void printTokens() const ;
};

#endif //JSON_PARSER_QUERYSCANNER_H