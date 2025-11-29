//
// Created by taha on 11/28/25.
//

#ifndef JSON_PARSER_SCANNER_H
#define JSON_PARSER_SCANNER_H
#include <iostream>
#include <ostream>
#include <string>
#include <vector>
#include <cctype>

enum TokenType {
    COMMA,
    COLON,
    LEFT_BRACE,
    RIGHT_BRACE,
    LEFT_BRACKET,
    RIGHT_BRACKET,
    NUMBER,
    STRING,
    TRUE,
    FALSE,
    NIL,
    EOS //end of text
};

class Token {
    TokenType type;
    std::string lexeme;
    int line;
public:
    Token(TokenType _type, const std::string& _lexeme, int _line):type(_type), lexeme(_lexeme), line(_line){}
    std::string& getLexeme() {return lexeme;}
    TokenType getType() const{return type;}
};


class Scanner {
    std::string text;
    int start = 0;
    int current = 0;
    int line = 1;
    std::vector<Token> tokens;
    void addToken(Token t) {
        tokens.push_back(t);
    }
    bool isEnd() const {
        return current >= text.size();
    }
    void scanToken() {
        while (isspace(peek())) {
            if (peek() == '\n') line++;
            advance();
        }
        switch (peek()) {
            case '{' :
                tokens.push_back(Token(LEFT_BRACE, "{", line));
                advance();
                break;
            case '}' :
                tokens.push_back(Token(RIGHT_BRACE, "}", line));
                advance();
                break;
            case '[' :
                tokens.push_back(Token(LEFT_BRACKET, "[", line));
                advance();
                break;
            case ']' :
                tokens.push_back(Token(RIGHT_BRACKET, "]", line));
                advance();
                break;
            case ',' :
                tokens.push_back(Token(COMMA, ",", line));
                advance();
                break;
            case ':' :
                tokens.push_back(Token(COLON, ":", line));
                advance();
                break;
            case 't':
                if (text.compare(start, 4, "true") == 0) {
                    tokens.push_back(Token(TRUE, "true", line));
                    advance(4);
                }else {
                    error();
                    advance();
                }
                break;
            case 'f':
                if (text.compare(start, 5, "false") == 0) {
                    tokens.push_back(Token(FALSE, "false", line));
                    advance(5);
                }else {
                    error();
                    advance();
                }
                break;
            case 'n':
                if (text.compare(start, 4, "null") == 0) {
                    tokens.push_back(Token(NIL, "null", line));
                    advance(4);
                }else {
                    error();
                    advance();
                }
                break;
            //The token is a number
            case '-':
            case '0':
            case '1':
            case '2':
            case '3':
            case '4':
            case '5':
            case '6':
            case '7':
            case '8':
            case '9': {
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
                    if (isEnd() || !isdigit(peek())) { error(); break; }
                    while (!isEnd() && isdigit(peek())) {
                        num.push_back(peek());
                        advance();
                    }
                }

                // fraction part
                if (!isEnd() && peek() == '.') {
                    num.push_back('.');
                    advance();
                    if (isEnd() || !isdigit(peek())) { error(); break; }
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
                    if (isEnd() || !isdigit(peek())) { error(); break; }
                    while (!isEnd() && isdigit(peek())) {
                        num.push_back(peek());
                        advance();
                    }
                }

                tokens.push_back(Token(NUMBER, num, line));
                break;
            }
            //The token is a string
            case '"':
                std::string temp ;//store the string without escaping chars
                advance();
                while (peek() != '"') {
                    if (peek() == '\\'){
                        advance();
                        //insert the escaped character
                        if (peek() == '"' || peek() == '\\' || peek() == '/') {
                            temp.push_back(peek());
                        }
                        //we ignore whitespaces for the moment (we will treat them differently later)
                        else if (peek() != 'b' && peek() != 't' && peek() != 'n' && peek() != 'r' && peek() != 'f') {
                            error();
                        }
                    }
                    else {
                        temp.push_back(peek());
                    }
                    advance();
                }
                tokens.push_back(Token(STRING, temp, line));
                advance(); //jump the "
                break;
        }
        //unrecognized token
        error();
        advance();
    }

    void error() {
        // std::cout << "Error at line " << start << std::endl;
    }
    char peek() const {
        if (isEnd()) return '\0';
        return text[current];
    }
    void advance(int i=1) {
        current+=i;
    }
public:

    Scanner(const std::string& _text):text(_text){}

    void scanTokens() {
        while (!isEnd()) {
            start = current;
            scanToken();
        }
        tokens.push_back(Token(TokenType::EOS, "", 0));
    }

    public : std::vector<Token>& getTokens() {return tokens;}

};
#endif //JSON_PARSER_SCANNER_H