//
// Created by taha on 11/28/25.
//

#ifndef JSON_PARSER_SCANNER_H
#define JSON_PARSER_SCANNER_H
#include <iostream>
#include <ostream>
#include <string>
#include <vector>

enum TokenType {
    COMMA,
    COLON,
    LEFT_BRACE,
    RIGHT_BRACE,
    LEFT_BRACKET,
    RIGHT_BRACKET,
    NUMBER,
    STRING,
    KEYWORD,
    EOS //end of text
};

class Token {
    TokenType type;
    std::string lexeme;
    int line;
public:
    Token(TokenType _type, const std::string& _lexeme, int _line):type(_type), lexeme(_lexeme), line(_line){}
    std::string& getLexeme() {return lexeme;}
};


class Scanner {
    std::string text;
    int start = 0;
    int current = 0;
    int line = 1;
    std::vector<Token> tokens;

    bool isEnd() {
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
        }
        //unrecognized token
        error();
        advance();
    }

    void error() {
        // std::cout << "Error at line " << start << std::endl;
    }
    char peek() const {
        return text[current];
    }
    void advance() {
        current++;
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