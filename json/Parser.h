//
// Created by taha on 11/30/25.
//

#ifndef JSON_PARSER_PARSER_H
#define JSON_PARSER_PARSER_H
// #include <string.h>
// #include <iostream>
// #include <unordered_map>

// #include "Scanner.h"
// #include "AstNodes.h"
// #include "../Error.h"

#include "AstNodes.h"
#include "../Error.h"

class Parser {
    std::vector<Token> tokens;
    int start = 0, current = 0;

    //Get current token
    const Token& peek() const;
    //Check the end of file
    bool isEnd() ;
    //Advance to next token and return the consumed token
    const Token& advance();
    const Token& previous() const;
    //Check if the current token matches the given type, and advance if so
    bool match(TokenType type) ;
    //Checks if the current token type matches the given type
    bool check(TokenType type) ;
    //Triggers error if the given token does not match the current one
    void consume(TokenType t, std::string msg);
    void error(std::string msg) ;
    //Synchronize when we found an error, following the panic mode error recovery
    void synchronize();
    //Parses a value and returns the ValueNode (it consumes the current token)
    ValueNode* value();
    //Parses an object and returns ObjectNode
    ObjectNode* object();
    //Helper method to get the members(a member is a key:value pair) contained inside an object, it returns ObjectNode
    ObjectNode* members();
    //Parses an array and returns ArrayNode
    ArrayNode* array();
    //Helper method to get elements(elements are values seperated by commas) contained inside an array
    ArrayNode* elements();

public:
    Parser(std::vector<Token> _tokens);
    AstNode* parse();
};
#endif //JSON_PARSER_PARSER_H