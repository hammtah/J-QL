#ifndef JSON_PARSER_ERROR_H
#define JSON_PARSER_ERROR_H

#include <sstream>
#include "json/Token.h"
#include "Query/QueryToken.h"

class Error : public std::exception {
protected:
    std::string msg;
public:
    static int errors;
    virtual std::string getMsg() = 0;
    const char* what() const noexcept override {
        return msg.c_str();
    }
};

inline int Error::errors = 0;

class ParseError : public Error {
    Token t;
public:
    ParseError(Token _t, std::string _msg) : t(_t) {
        std::ostringstream oss;
        oss << "Error in line " << t.getLine() << " at column " << t.getColumn()
            << " " << _msg << " but got " << t.getLexeme();
        msg = oss.str();
        errors++;
    }

    std::string getMsg() override {
        return msg;
    }
};

class ScannError : public Error {
public:
    ScannError(char _c, int _line, int _column) {
        std::ostringstream oss;
        oss << "Unexpected token '" << _c << "' in line " << _line << " at column " << _column;
        msg = oss.str();
        errors++;
    }

    std::string getMsg() override {
        return msg;
    }
};

class QueryError : public Error {
public:
    QueryError(const QueryToken& t, std::string _msg) {
        std::ostringstream oss;
        oss << "Query error in line " << t.getLine() << " at column " << t.getColumn()
            << " " << _msg;
        if (!t.getLexeme().empty()) {
            oss << " but got " << t.getLexeme();
        }
        msg = oss.str();
        errors++;
    }

    std::string getMsg() override {
        return msg;
    }
};

class QueryScanError : public Error {
public:
    QueryScanError(const std::string& what, int line, int column) {
        std::ostringstream oss;
        oss << "Query scan error: " << what << " at line " << line << " column " << column;
        msg = oss.str();
        errors++;
    }

    std::string getMsg() override {
        return msg;
    }
};

#endif //JSON_PARSER_ERROR_H
