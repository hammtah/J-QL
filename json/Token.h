//
// Created by taha on 12/8/25.
//

#ifndef JSON_PARSER_TOKEN_H
#define JSON_PARSER_TOKEN_H
#include <string>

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

//Helper array to print out the token
inline std::string TokenTypes[]={"COMMA", "COLON", "LEFT_BRACE","RIGHT_BRACE",
                        "LEFT_BRACKET", "RIGHT_BRACKET" "NUMBER", "STRING",
                            "TRUE", "FALSE", "NIL", "EOS" };

class Token {
    TokenType type;
    std::string lexeme;
    int line;
    int column;
public:
    //Constructors
    Token():type(TokenType::EOS), lexeme(""), line(0){}
    Token(TokenType _type, const std::string& _lexeme, int _line, int _column):type(_type), lexeme(_lexeme), line(_line), column(_column){}

    //Getters
    const std::string& getLexeme() const{return lexeme;}
    TokenType getType() const{return type;}
    int getLine()const {return line;}
    int getColumn()const {return column;}
    //Operators
    Token& operator=(const Token& t) {
        type = t.type;
        lexeme = t.lexeme;
        line = t.line;
        return *this;
    }
    friend std::ostream& operator<<(std::ostream& o, const Token& t);
};

inline std::ostream& operator<<(std::ostream& o, const Token& t) {
    o << "Lexeme: " << t.lexeme << " | Type: " << TokenTypes[t.type] << " | Line: " << t.line << '\n';
    return o;
}


#endif //JSON_PARSER_TOKEN_H