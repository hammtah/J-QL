//
// Created by taha on 11/30/25.
//

#ifndef JSON_PARSER_PARSER_H
#define JSON_PARSER_PARSER_H
#include "Scanner.h"
class Parser {
    std::vector<Token> tokens;
    int start = 0, current = 0;

    Token peek() {
        return tokens[current];
    }
    bool isEnd() {
        return (peek().getType() == EOS);
    }
    void advance() {
        if (!isEnd())
            current++;
    }
public:
    Parser(std::vector<Token> _tokens):tokens(std::move(_tokens)){}
};
#endif //JSON_PARSER_PARSER_H