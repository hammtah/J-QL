//
// Created by taha on 12/8/25.
//

#ifndef JSON_PARSER_ERROR_H
#define JSON_PARSER_ERROR_H

#include <sstream>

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
int Error::errors = 0;

class ParseError : public Error {
    Token t;
public :
    ParseError(Token _t, std::string _msg) : t(_t) {
        msg = std::move(_msg);
        errors++;
    }

    std::string getMsg() override{
        std::ostringstream oss;
        oss << "Error in line " << t.getLine() << " at '" << t.getLexeme() << "' " << msg << std::endl;
        return oss.str();
    }
};
class ScannError : public Error {
    //...
};
#endif //JSON_PARSER_ERROR_H