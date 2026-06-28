#include "Parser.h"
#include <iostream>

const Token& Parser::peek() const {
    return tokens[current];
}

bool Parser::isEnd() {
    return check(EOS);
}

const Token& Parser::advance() {
    if (!isEnd()) {
        current++;
    }
    return previous();
}

const Token& Parser::previous() const {
    if (current == 0) return tokens[0];
    return tokens[current - 1];
}

bool Parser::match(TokenType type) {
    if (check(type)) {
        advance();
        return true;
    }
    return false;
}

bool Parser::check(TokenType type) {
    return peek().getType() == type;
}

void Parser::consume(TokenType t, std::string msg) {
    if (!match(t)) {
        error(msg);
    }
}

void Parser::error(std::string msg) {
    throw ParseError(peek(), msg);
}

void Parser::synchronize() {
    while (!isEnd()) {
        if (check(RIGHT_BRACE) || check(RIGHT_BRACKET) || check(COMMA)) {
            return;
        }
        advance();
    }
}

std::unique_ptr<ValueNode> Parser::value() {
    auto v = std::make_unique<ValueNode>();
    if (check(STRING) || check(NUMBER) || check(NIL) || check(TRUE) || check(FALSE)) {
        v->setToken(peek());
        advance();
    } else if (check(LEFT_BRACE)) {
        v->setObjectNode(object());
    } else if (check(LEFT_BRACKET)) {
        v->setArrayNode(array());
    } else {
        consume(NIL, "Unexpected value");
    }
    return v;
}

std::unique_ptr<ObjectNode> Parser::object() {
    auto ob = std::make_unique<ObjectNode>(std::unordered_map<std::string, std::unique_ptr<ValueNode>>());
    try {
        consume(LEFT_BRACE, "Expected {");
        if (match(RIGHT_BRACE)) {
            return ob;
        }
        ob = members();
        consume(RIGHT_BRACE, "Expected , or }");
    } catch (Error& e) {
        std::cout << e.getMsg() << std::endl;
        synchronize();
    }
    return ob;
}

std::unique_ptr<ObjectNode> Parser::members() {
    std::unordered_map<std::string, std::unique_ptr<ValueNode>> mp;
    do {
        consume(STRING, "Expected string key");
        std::string lexeme = previous().getLexeme();
        consume(COLON, "Expected :");
        mp.emplace(lexeme, value());
    } while (match(COMMA));
    return std::make_unique<ObjectNode>(std::move(mp));
}

std::unique_ptr<ArrayNode> Parser::array() {
    auto arr = std::make_unique<ArrayNode>(std::vector<std::unique_ptr<ValueNode>>());
    try {
        consume(LEFT_BRACKET, "Expected [");
        if (match(RIGHT_BRACKET)) {
            return arr;
        }
        arr = elements();
        consume(RIGHT_BRACKET, "Expected , or ]");
    } catch (Error& e) {
        std::cout << e.getMsg() << std::endl;
        synchronize();
    }
    return arr;
}

std::unique_ptr<ArrayNode> Parser::elements() {
    std::vector<std::unique_ptr<ValueNode>> values;
    do {
        values.push_back(value());
    } while (match(COMMA));
    return std::make_unique<ArrayNode>(std::move(values));
}

Parser::Parser(std::vector<Token> _tokens) : tokens(std::move(_tokens)) {}

std::unique_ptr<AstNode> Parser::parse() {
    auto root = value();
    try {
        consume(EOS, "Expected end of file");
    } catch (Error& e) {
        std::cout << e.getMsg() << std::endl;
    }
    if (Error::errors > 0) {
        std::cout << Error::errors << " errors found" << std::endl;
        throw std::runtime_error("Parsing Error: Errors encountered during parsing");
    }
    return root;
}
