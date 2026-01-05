//
// Created by taha on 12/19/25.
//

#ifndef JSON_PARSER_QUERYPARSER_H
#define JSON_PARSER_QUERYPARSER_H
#include <vector>
#include "QueryToken.h"
#include "QueryScanner.h"
#include "QueryNodes.h"

class QueryParser{

std::vector<QueryToken> tokens;
int start = 0, current = 0;

//Get current token
const QueryToken& peek() const{
    return tokens[current];
}
//Check the end of file
bool isEnd() {
    return check(QueryTokenType::QEOS);
}
//Advance to next token and return the consumed token
const QueryToken& advance() {
    if (!isEnd()) {
        current++;
    }
    return previous();
}
const QueryToken& previous() const{
    if (current == 0) return tokens[0];
    return tokens[current-1];
}
//Check if the current token matches the given type, and advance if so
bool match(QueryTokenType type) {
    if (check(type)) {
        advance();
        return true;
    }
    return false;
}
//Checks if the current token type matches the given type
bool check(QueryTokenType type) {
    return (peek().getType() == type);
}

//Triggers error if the given token does not match the current one
void consume(QueryTokenType t, std::string msg) {
    // try{
    if (!match(t)) error(msg);
    //the errors are synchronized for every block(object, array), but if you want to centralize the error printing and synchronization for every error then uncomment this:
    // }catch (Error e) {
    //     std::cout << e.getMsg() << std::endl;
    //     synchronize();
    // }
}
void error(std::string msg) {
    // throw ParseError(peek(), msg);
    std::cout << msg << std::endl;
    // exit(-1);
}
public:
    QueryParser(std::vector<QueryToken> _tokens):tokens(std::move(_tokens)){}
    Query parse() {
        Query q;
        while (!isEnd()) {
            if (match(QueryTokenType::QIDENTIFIER)) {
                q.insert(new FieldStep(previous().getLexeme()));
            }else if (match(QueryTokenType::QLBRACKET)) {
                if (match(QueryTokenType::QNUMBER)) {
                    q.insert(new ArrayIndexStep(atoi(previous().getLexeme().c_str())));
                }else if (match(QueryTokenType::QSTRING)) {
                    q.insert(new ObjectIndexStep(previous().getLexeme()));
                }else if (match(QueryTokenType::QSTAR)) {
                    q.insert(new ArrayAllStep());
                }
                else {
                    error("");
                    advance();
                }
            }else {
                error("");
                advance();
            }

        }

        // q.print();

        return q;
    }

};
#endif //JSON_PARSER_QUERYPARSER_H