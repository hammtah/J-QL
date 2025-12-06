//
// Created by taha on 11/30/25.
//

#ifndef JSON_PARSER_PARSER_H
#define JSON_PARSER_PARSER_H
#include <string.h>
#include <iostream>
#include "Scanner.h"
#include "AstNodes.h"

class Parser {
    std::vector<Token> tokens;
    int start = 0, current = 0;

    //Get current token
    const Token& peek() const{
        return tokens[current];
    }
    bool isEnd() {
        return check(EOS);
    }
    //Advance to next token and return the consumed token
    const Token& advance() {
        if (!isEnd()) {
            current++;
        }
        return previous();
    }
    const Token& previous() const{
        if (current == 0) return tokens[0];
        return tokens[current-1];
    }
    //Check if the current token matches the given type, and advance if true
    bool match(TokenType type) {
        if (check(type)) {
            advance();
            return true;
        }
        return false;
    }
    //Checks if the current token type matches the given type
    bool check(TokenType type) {
        return (peek().getType() == type);
    }

    //Calls error(TokenType,msg) if the given token does not match the current one
    void consume(TokenType t, std::string msg) {
            // try{
                if (!match(t)) error(msg);
            //the errors are synchronized for every block(object, array), but if you want to centralize the error printing and synchronization for every error then uncomment this:
            // }catch (Error e) {
            //     std::cout << e.getMsg() << std::endl;
            //     synchronize();
            // }
    }
    void error(std::string msg) {
        throw Error(peek(), msg);
    }
    void synchronize() {
        //while i didn't find the synch point(rightbrace or rightbracket or comma) continue consuming
        while (!isEnd()) {
            if (check(RIGHT_BRACE) || check(RIGHT_BRACKET) || check(COMMA)) return;
            advance();
        }
    }

    //returns the valuenode, it consumes the current token
    ValueNode* value() {
        auto v = new ValueNode();
        if (peek().getType() == STRING || peek().getType() == NUMBER || peek().getType() == NIL || peek().getType() == TRUE || peek().getType() == FALSE) {
            Token t = peek();
            v->setToken(t);
            advance();//Consume token
        }
        else {
            if (peek().getType() == LEFT_BRACE)
                v->setObjectNode(object());
            else if (peek().getType() == LEFT_BRACKET)
                v->setArrayNode(array());
            else
                consume(NIL, "Unexpected value ");
        }
        return v;
    }

    ObjectNode* object() {
        ObjectNode* ob;
        try{
            consume(LEFT_BRACE, "Expected {");
            //If the object is empty return new object with an empty list of values
            if (match(RIGHT_BRACE)) return new ObjectNode(std::vector<std::pair<std::string,ValueNode*>>());
            ob = members();
            consume(RIGHT_BRACE, "Expected , or }");
        }catch (Error e) {
            std::cout << e.getMsg() << std::endl;
            synchronize();
        }
        return ob;
    }
    ObjectNode* members() {
        auto mp = std::vector<std::pair<std::string,ValueNode*>>();
        do {
            consume(STRING, "Expected string key");
            std::string lexeme = previous().getLexeme();//get the string value if we had consumed a string, else return nullptr
            consume(COLON, "Expected :");
            auto v = value();
            mp.push_back({lexeme, v});
        }while (match(COMMA));
        return new ObjectNode(mp);
    }

    ArrayNode* array() {
        ArrayNode* arr;
        try {
            consume(LEFT_BRACKET, "Expected [");
            //if the array is empty return new array with an empty list of values
            if (match(RIGHT_BRACKET)) return new ArrayNode(std::vector<ValueNode*>());
            arr = elements();
            consume(RIGHT_BRACKET, "Expected , or ]");
        }catch (Error e) {
            std::cout << e.getMsg() << std::endl;
            synchronize();
        }
        return arr;
    }
    ArrayNode* elements() {
        std::vector<ValueNode*> values;
        do {
            values.push_back(value());
        }while (match(COMMA));
        return new ArrayNode(values);
    }

public:
    Parser(std::vector<Token> _tokens):tokens(std::move(_tokens)){}
    AstNode* parse() {
        auto root = value();
        try {
            consume(EOS, "Expected end of file");
        }catch (Error e) {
            std::cout << e.getMsg() << std::endl;
        }
        if (Error::errors > 0) {
            std::cout << Error::errors << " errors found" << std::endl;
            throw std::runtime_error("Parsing Error: Errors encountered during parsing");
        }
        return root;
    }
};
#endif //JSON_PARSER_PARSER_H