//
// Created by taha on 1/17/26.
//

#include <string>
#include <vector>
#include <cctype>
#include <iostream>
#include <stdexcept>
#include "QueryScanner.h"
#include <iosfwd>
#include <sstream>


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
        (peek() == '\n') ? column = 1 : column++;
    }

    void QueryScanner::advance(size_t i) {
        current += i;
        incrementColumn();
    }

    void QueryScanner::addToken(QueryTokenType type, const std::string& lexeme) {
        tokens.emplace_back(type, lexeme, line, column);
    }

    void QueryScanner::error(const std::string& what) {
        std::ostringstream oss;
        oss << "Scan error: " << what << " at line " << line << " column " << column;
        throw std::runtime_error(oss.str());
    }

    void QueryScanner::ignoreSpaces() {
        while (!isEnd() && std::isspace(static_cast<unsigned char>(peek()))) {
            if (peek() == '\n') {
                line++;
                column = 0; // will be incremented to 1 by advance()
            }
            advance();
        }
        start = current;
    }

    void QueryScanner::parseString() {
        // consume opening quote
        advance();
        std::string value;

        while (!isEnd() && peek() != '"') {
            if (peek() == '\\') {
                // handle simple escapes: \" and \\
                advance();
                char c = peek();
                switch (c) {
                    case '"': value.push_back('"'); break;
                    case '\\': value.push_back('\\'); break;
                    // you can extend escapes as needed
                    default:
                        error("invalid escape in string");
                }
            } else {
                value.push_back(peek());
            }
            advance();
        }

        if (isEnd()) {
            error("unterminated string");
        }

        // consume closing quote
        advance();
        addToken(QueryTokenType::QSTRING, value);
    }

    void QueryScanner::parseNumber() {
        std::string num;

        // optional minus
        if (peek() == '-') {
            // '-' must be followed by a digit
            if (!std::isdigit(static_cast<unsigned char>(peekNext()))) {
                error("'-' not followed by digit in number");
            }
            num.push_back('-');
            advance();
        }

        // digits (at least one)
        if (!std::isdigit(static_cast<unsigned char>(peek()))) {
            error("expected digit in number");
        }
        while (!isEnd() && std::isdigit(static_cast<unsigned char>(peek()))) {
            num.push_back(peek());
            advance();
        }

        // no fraction or exponent allowed in query numbers
        // do not consume '.'; it should be a DOT token
        addToken(QueryTokenType::QNUMBER, num);
    }

    void QueryScanner::parseIdentifier() {
        std::string id;

        // first char: letter or underscore
        if (std::isalpha(static_cast<unsigned char>(peek())) || peek() == '_') {
            id.push_back(peek());
            advance();
        } else {
            error("identifier must start with a letter or underscore");
        }

        // subsequent: letters, digits, underscore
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
                // negative number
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
                    // unrecognized character
                    error(std::string("unexpected character '") + c + "'");
                }
                break;
        }
    }

    QueryScanner::QueryScanner(std::string _text) : text(std::move(_text)) {}

    void QueryScanner::scanTokens() {
        while (!isEnd()) {
            start = current;
            try {
                scanToken();
            } catch (const std::exception& e) {
                std::cout << e.what() << std::endl;
                // try to recover by skipping one character
                if (!isEnd()) advance();
            }
        }
        tokens.emplace_back(QueryTokenType::QEOS, "", line, 0);
    }

    const std::vector<QueryToken>& QueryScanner::getTokens() const { return tokens; }

    void QueryScanner::printTokens() const {
        for (const auto& t : tokens) {
            std::cout << t;
        }
    }

