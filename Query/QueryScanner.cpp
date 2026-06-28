#include <string>
#include <vector>
#include <cctype>
#include <iostream>
#include <sstream>
#include "QueryScanner.h"
#include "../Error.h"

bool QueryScanner::isEnd() const {
    return current >= text.size();
}

char QueryScanner::peek() const {
    if (isEnd()) return '\0';
    return text[current];
}

char QueryScanner::peekNext() const {
    if (current + 1 >= text.size()) return '\0';
    return text[current + 1];
}

void QueryScanner::incrementColumn() {
    if (peek() == '\n') {
        column = 1;
    } else {
        column++;
    }
}

void QueryScanner::advance(size_t i) {
    current += i;
    incrementColumn();
}

void QueryScanner::addToken(QueryTokenType type, const std::string& lexeme) {
    tokens.emplace_back(type, lexeme, line, column);
}

void QueryScanner::error(const std::string& what) {
    throw QueryScanError(what, line, column);
}

void QueryScanner::ignoreSpaces() {
    while (!isEnd() && std::isspace(static_cast<unsigned char>(peek()))) {
        if (peek() == '\n') {
            line++;
            column = 0;
        }
        advance();
    }
    start = current;
}

void QueryScanner::parseString() {
    advance();
    std::string value;

    while (!isEnd() && peek() != '"') {
        if (peek() == '\\') {
            advance();
            char c = peek();
            switch (c) {
                case '"': value.push_back('"'); break;
                case '\\': value.push_back('\\'); break;
                default:
                    error("invalid escape in string");
            }
        } else {
            value.push_back(peek());
        }
        advance();
    }

    if (isEnd()) {
        if (lenient) {
            addToken(QueryTokenType::QSTRING, value);
            return;
        }
        error("unterminated string");
    }

    advance();
    addToken(QueryTokenType::QSTRING, value);
}

void QueryScanner::parseNumber() {
    std::string num;

    if (peek() == '-') {
        if (!std::isdigit(static_cast<unsigned char>(peekNext()))) {
            error("'-' not followed by digit in number");
        }
        num.push_back('-');
        advance();
    }

    if (!std::isdigit(static_cast<unsigned char>(peek()))) {
        error("expected digit in number");
    }
    while (!isEnd() && std::isdigit(static_cast<unsigned char>(peek()))) {
        num.push_back(peek());
        advance();
    }

    addToken(QueryTokenType::QNUMBER, num);
}

void QueryScanner::parseIdentifier() {
    std::string id;

    if (std::isalpha(static_cast<unsigned char>(peek())) || peek() == '_') {
        id.push_back(peek());
        advance();
    } else {
        error("identifier must start with a letter or underscore");
    }

    while (!isEnd()) {
        char c = peek();
        if (std::isalnum(static_cast<unsigned char>(c)) || c == '_') {
            id.push_back(c);
            advance();
        } else {
            break;
        }
    }

    addToken(QueryTokenType::QIDENTIFIER, id);
}

void QueryScanner::scanToken() {
    ignoreSpaces();
    if (isEnd()) return;

    char c = peek();
    switch (c) {
        case '[':
            addToken(QueryTokenType::QLBRACKET, "[");
            advance();
            break;
        case ']':
            addToken(QueryTokenType::QRBRACKET, "]");
            advance();
            break;
        case '.':
            addToken(QueryTokenType::QDOT, ".");
            advance();
            break;
        case '"':
            parseString();
            break;
        case '-':
            parseNumber();
            break;
        case '*':
            addToken(QueryTokenType::QSTAR, "*");
            advance();
            break;
        default:
            if (std::isdigit(static_cast<unsigned char>(c))) {
                parseNumber();
            } else if (std::isalpha(static_cast<unsigned char>(c)) || c == '_') {
                parseIdentifier();
            } else {
                error(std::string("unexpected character '") + c + "'");
            }
            break;
    }
}

QueryScanner::QueryScanner(std::string _text) : text(std::move(_text)) {}

void QueryScanner::scanTokens(bool allowIncomplete) {
    lenient = allowIncomplete;
    while (!isEnd()) {
        start = current;
        scanToken();
    }
    tokens.emplace_back(QueryTokenType::QEOS, "", line, 0);
}

const std::vector<QueryToken>& QueryScanner::getTokens() const { return tokens; }

void QueryScanner::printTokens() const {
    for (const auto& t : tokens) {
        std::cout << t;
    }
}
