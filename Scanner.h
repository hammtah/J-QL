//
// Created by taha on 11/28/25.
//

#ifndef JSON_PARSER_SCANNER_H
#define JSON_PARSER_SCANNER_H
#include <iostream>
#include <ostream>
#include <vector>
#include <cctype>

#include "Error.h"
#include "Token.h"

class Scanner {
    std::string text; //Text to scan
    int start = 0;
    int current = 0;
    int line = 1;
    int column = 1;
    std::vector<Token> tokens;
    //Add token to recognized token list
    void addToken(TokenType _type, const std::string& _lexeme) {
        tokens.push_back(Token(_type, _lexeme, line, column));
    }
    //Check the end of file
    bool isEnd() const {
        return current >= text.size();
    }
    //Ignore spaces and increments line number
    void ignoreSpaces() {
        while (isspace(peek()) && !isEnd()) {
            if (peek() == '\n') {
                line++;
            }
            advance();
        }
        start = current;
    }

    void parseString() {
        std::string temp ;//store the string without escaping chars
        advance();
        while (peek() != '"' && !isEnd()) {
            if (peek() == '\\'){
                advance();
                //insert the escaped character
                if (peek() == '"' || peek() == '\\' || peek() == '/') {
                    temp.push_back(peek());
                }
                //we ignore whitespaces for the moment (we will treat them differently later)
                else if (peek() != 'b' && peek() != 't' && peek() != 'n' && peek() != 'r' && peek() != 'f') {
                    error();
                    return;
                }
            }
            else {
                temp.push_back(peek());
            }
            advance();
        }
        if (isEnd()) {
            error();
            return;
        }
        addToken(STRING, temp);
        advance(); //jump the "
    }

    void parseNum() {
            std::string num;

            // optional minus
            if (peek() == '-') {
                num.push_back(peek());
                advance();
            }

            // integer part
            if (!isEnd() && peek() == '0') {
                num.push_back('0');
                advance();
            } else {
                if (isEnd() || !isdigit(peek())) { error(); return; }
                while (!isEnd() && isdigit(peek())) {
                    num.push_back(peek());
                    advance();
                }
            }

            // fraction part
            if (!isEnd() && peek() == '.') {
                num.push_back('.');
                advance();
                if (isEnd() || !isdigit(peek())) { error(); return; }
                while (!isEnd() && isdigit(peek())) {
                    num.push_back(peek());
                    advance();
                }
            }

            // exponent part
            if (!isEnd() && (peek() == 'e' || peek() == 'E')) {
                num.push_back(peek());
                advance();
                if (!isEnd() && (peek() == '+' || peek() == '-')) {
                    num.push_back(peek());
                    advance();
                }
                if (isEnd() || !isdigit(peek())) { error(); return; }
                while (!isEnd() && isdigit(peek())) {
                    num.push_back(peek());
                    advance();
                }
            }

            addToken(NUMBER, num);
    }

    //Check if a keyword(true,false,null) has reached its end
    bool endsKeyword(const std::string& keyword) const{
        return ( (current + keyword.length() >= text.size()) || ( text[current + keyword.length()]==',' || text[current + keyword.length()]==']' || text[current + keyword.length()]=='}' || isspace(text[current + keyword.length()])) );
    }
    void scanToken() {
        ignoreSpaces();
        switch (peek()) {
            case '{' :
                addToken(LEFT_BRACE, "{");
                advance();
                break;
            case '}' :
                addToken(RIGHT_BRACE, "}");
                advance();
                break;
            case '[' :
                addToken(LEFT_BRACKET, "[");
                advance();
                break;
            case ']' :
                addToken(RIGHT_BRACKET, "]");
                advance();
                break;
            case ',' :
                addToken(COMMA, ",");
                advance();
                break;
            case ':' :
                addToken(COLON, ":");
                advance();
                break;
            case 't':
                if ( (text.compare(start, 4, "true") == 0) && endsKeyword("true") ) {
                    addToken(TRUE, "true");
                    advance(4);
                }else {
                    error();
                    advance();
                }
                break;
            case 'f':
                if ( (text.compare(start, 5, "false") == 0) && endsKeyword("false") ) {
                    addToken(FALSE, "false");
                    advance(5);
                }else {
                    error();
                    advance();
                }
                break;
            case 'n':
                if ((text.compare(start, 4, "null") == 0) && endsKeyword("null") ) {
                    addToken(NIL, "null");
                    advance(4);
                }else {
                    error();
                    advance();
                }
                break;
            //The token is a number
            case '-': case '0': case '1':case '2':case '3': case '4':
            case '5': case '6': case '7': case '8':case '9':
                parseNum();
                break;
            //The token is a string
            case '\"':
                parseString();
                break;
            case '\0':
                break;
            default:
                //unrecognized token
                error();
                advance();
                break;
        }

    }

    void error() {
        throw ScannError(peek(), line, column);
        // std::cout << "Error at line " << line << std::endl;
        //throw ScanningError(peek(), msg):Error;
        //expected string but got current-start
    }
    char peek() const {
        if (isEnd()) return '\0';
        return text[current];
    }
    void advance(int i=1) {
        current+=i;
        incrementColumn();
    }
    void incrementColumn() {
        (peek() == '\n') ? column = 1 : column++;
    }
public:

    Scanner(std::string _text):text(std::move(_text)){}

    void scanTokens() {
        while (!isEnd()) {
            start = current;
            try {
                scanToken();
            }catch (Error& e) {
                std::cout << e.getMsg() << std::endl;
                advance();
            }
        }
        tokens.push_back(Token(TokenType::EOS, "", line, 0));
    }

    const std::vector<Token>& getTokens() const{return tokens;}

    void printTokens() {
        for (auto& t: tokens) {
            std::cout << t;
        }
    }
};
#endif //JSON_PARSER_SCANNER_H