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

std::string TokenTypes[]={"COMMA", "COLON", "LEFT_BRACE","RIGHT_BRACE",
                        "LEFT_BRACKET", "RIGHT_BRACKET" "NUMBER", "STRING",
                            "TRUE", "FALSE", "NIL", "EOS" };

class Token {
    TokenType type;
    std::string lexeme;
    int line;
public:
    Token():type(TokenType::EOS), lexeme(""), line(0){}
    Token(TokenType _type, const std::string& _lexeme, int _line):type(_type), lexeme(_lexeme), line(_line){}
    const std::string& getLexeme() const{return lexeme;}
    TokenType getType() const{return type;}
    Token& operator=(const Token& t) {
        type = t.type;
        lexeme = t.lexeme;
        line = t.line;
        return *this;
    }
    int getLine() {
        return line;
    }
    friend std::ostream& operator<<(std::ostream& o, const Token& t);
};

std::ostream& operator<<(std::ostream& o, const Token& t) {
    o << "Lexeme: " << t.lexeme << " | Type: " << TokenTypes[t.type] << " | Line: " << t.line << std::endl;
    return o;
}

class Scanner {
    std::string text;
    int start = 0;
    int current = 0;
    int line = 1;
    std::vector<Token> tokens;
    //Add token to recognized tokens list
    void addToken(TokenType _type, const std::string& _lexeme) {
        tokens.push_back(Token(_type, _lexeme, line));
    }
    //Check the end of file
    bool isEnd() const {
        return current >= text.size();
    }
    //Ignore spaces and increments line number
    void ignoreSpaces() {
        while (isspace(peek())) {
            if (peek() == '\n') line++;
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
            default:
                //unrecognized token
                error();
                advance();
                break;
        }

    }

    void error() {
        // std::cout << "Error at line " << line << std::endl;
    }
    char peek() const {
        if (isEnd()) return '\0';
        return text[current];
    }
    void advance(int i=1) {
        current+=i;
    }
public:

    Scanner(std::string _text):text(std::move(_text)){}

    void scanTokens() {
        while (!isEnd()) {
            start = current;
            scanToken();
        }
        tokens.push_back(Token(TokenType::EOS, "", 0));
    }

    const std::vector<Token>& getTokens() const{return tokens;}

    void printTokens() {
        for (auto& t: tokens) {
            std::cout << t;
        }
    }
};
#endif //JSON_PARSER_SCANNER_H