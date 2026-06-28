#ifndef JSON_PARSER_PARSER_H
#define JSON_PARSER_PARSER_H

#include <memory>
#include "AstNodes.h"
#include "../Error.h"

class Parser {
    std::vector<Token> tokens;
    int current = 0;

    const Token& peek() const;
    bool isEnd();
    const Token& advance();
    const Token& previous() const;
    bool match(TokenType type);
    bool check(TokenType type);
    void consume(TokenType t, std::string msg);
    void error(std::string msg);
    void synchronize();
    std::unique_ptr<ValueNode> value();
    std::unique_ptr<ObjectNode> object();
    std::unique_ptr<ObjectNode> members();
    std::unique_ptr<ArrayNode> array();
    std::unique_ptr<ArrayNode> elements();

public:
    explicit Parser(std::vector<Token> _tokens);
    std::unique_ptr<AstNode> parse();
};

#endif //JSON_PARSER_PARSER_H
