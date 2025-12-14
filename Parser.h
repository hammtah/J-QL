//
// Created by taha on 11/30/25.
//

#ifndef JSON_PARSER_PARSER_H
#define JSON_PARSER_PARSER_H
#include <string.h>
#include <iostream>
#include <unordered_map>

#include "Scanner.h"
#include "AstNodes.h"
#include "Error.h"

class Parser {
    std::vector<Token> tokens;
    int start = 0, current = 0;

    //Get current token
    const Token& peek() const{
        return tokens[current];
    }
    //Check the end of file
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
    //Check if the current token matches the given type, and advance if so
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

    //Triggers error if the given token does not match the current one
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
        throw ParseError(peek(), msg);
    }
    //Synchronize when we found an error, following the panic mode error recovery
    void synchronize() {
        //while i didn't find the synch point(rightbrace or rightbracket or comma) continue consuming
        while (!isEnd()) {
            if (check(RIGHT_BRACE) || check(RIGHT_BRACKET) || check(COMMA)) return;
            advance();
        }
    }

    //Parses a value and returns the ValueNode (it consumes the current token)
    ValueNode* value() {
        auto v = new ValueNode();
        if (check(STRING) || check(NUMBER) || check(NIL) || check(TRUE) || check(FALSE)) {
            v->setToken(peek());
            advance();//Consume token
        }
        else {
            if (check(LEFT_BRACE))
                v->setObjectNode(object());
            else if (check(LEFT_BRACKET))
                // v->setArrayNode(array());
                return v;
            else
                consume(NIL, "Unexpected value ");
        }
        return v;
    }

    //Parses an object and returns ObjectNode
    ObjectNode* object() {
        ObjectNode* ob;
        try{
            consume(LEFT_BRACE, "Expected {");
            //If the object is empty return new object with an empty list of values
            if (match(RIGHT_BRACE)) return new ObjectNode(std::unordered_map<std::string,ValueNode*>());
            //Else call members to get the values of the object
            ob = members();
            consume(RIGHT_BRACE, "Expected , or }");
        }catch (Error& e) {
            std::cout << e.getMsg() << std::endl;
            synchronize();
        }
        return ob;
    }
    //Helper method to get the members(a member is a key:value pair) contained inside an object, it returns ObjectNode
    ObjectNode* members() {
        auto mp = std::unordered_map<std::string,ValueNode*>();
        do {
            consume(STRING, "Expected string key");
            std::string lexeme = previous().getLexeme();
            consume(COLON, "Expected :");
            auto v = value();
            mp.insert({lexeme, v});
        }while (match(COMMA));
        return new ObjectNode(mp);
    }

    //Parses an array and returns ArrayNode
    // ArrayNode* array() {
    //     ArrayNode* arr;
    //     try {
    //         consume(LEFT_BRACKET, "Expected [");
    //         //if the array is empty return new array with an empty list of values
    //         if (match(RIGHT_BRACKET)) return new ArrayNode(std::vector<AstNode*>());
    //         arr = elements();
    //         consume(RIGHT_BRACKET, "Expected , or ]");
    //     }catch (Error& e) {
    //         std::cout << e.getMsg() << std::endl;
    //         synchronize();
    //     }
    //     return arr;
    // }
    // //Helper method to get elements(elements are values seperated by commas) contained inside an array
    // ArrayNode* elements() {
    //     std::vector<AstNode*> values;
    //     do {
    //         values.push_back(value());
    //     }while (match(COMMA));
    //     return new ArrayNode(values);
    // }

public:
    Parser(std::vector<Token> _tokens):tokens(std::move(_tokens)){}
    AstNode* parse() {
        auto root = value();
        try {
            //To prevent having multiple roots we should have the EOS after the first value
            consume(EOS, "Expected end of file");
        }catch (Error& e) {
            std::cout << e.getMsg() << std::endl;
        }
        if (Error::errors > 0) {
            std::cout << Error::errors << " errors found" << std::endl;
            throw std::runtime_error("Parsing Error: Errors encountered during parsing");
        }
        return root->getValue();
    }
};
#endif //JSON_PARSER_PARSER_H