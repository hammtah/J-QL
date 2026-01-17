//
// Created by taha on 12/8/25.
//

#ifndef JSON_PARSER_ERROR_H
#define JSON_PARSER_ERROR_H

#include <sstream>
#include "json/Token.h"

class Error: public std::exception {
protected:
    std::string msg;
public:
    static int errors;
    virtual std::string getMsg() =0;
    const char* what() const noexcept override {
        std::string tmp;
        tmp = msg;
        return tmp.c_str();
    }
};
inline int Error::errors = 0;

class ParseError : public Error {
    Token t;
public :
    ParseError(Token _t, std::string _msg) : t(_t) {
        msg = std::move(_msg);
        errors++;
    }

    std::string getMsg() override{
        std::ostringstream oss;
        oss << "Error in line " << t.getLine() << " at column " << t.getColumn() << " " << msg << " but got " << t.getLexeme();
        return oss.str();
    }
};
class ScannError : public Error {
    int line, column;
    char c;
public:
    ScannError(char _c, int _line, int _column):c(_c), line(_line), column(_column) {
        errors++;
    }
    std::string getMsg() override {
        std::ostringstream oss;
        oss << "Unexpected Token type '" << c << "' in line " << line << " at column " << column ;
        return oss.str();
    }
};
#endif //JSON_PARSER_ERROR_H