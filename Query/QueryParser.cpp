//
// Created by taha on 1/17/26.
//

#include <vector>
#include "QueryParser.h"
#include <string>
#include <sstream>
#include <stdexcept>
#include <iosfwd>
#include <iostream>
//Get current token
const QueryToken& QueryParser::peek() const{
    return tokens[current];
}
//Check the end of file
bool QueryParser::isEnd() {
    return check(QueryTokenType::QEOS);
}
//Advance to next token and return the consumed token
const QueryToken& QueryParser::advance() {
    if (!isEnd()) {
        current++;
    }
    return previous();
}
const QueryToken& QueryParser::previous() const{
    if (current == 0) return tokens[0];
    return tokens[current-1];
}
//Check if the current token matches the given type, and advance if so
bool QueryParser::match(QueryTokenType type) {
    if (check(type)) {
        advance();
        return true;
    }
    return false;
}
//Checks if the current token type matches the given type
bool QueryParser::check(QueryTokenType type) {
    return (peek().getType() == type);
}

//Triggers error if the given token does not match the current one
void QueryParser::consume(QueryTokenType t, std::string msg) {
    // try{
    if (!match(t)) error(msg);
    //the errors are synchronized for every block(object, array), but if you want to centralize the error printing and synchronization for every error then uncomment this:
    // }catch (Error e) {
    //     std::cout << e.getMsg() << std::endl;
    //     synchronize();
    // }
}
void QueryParser::error(std::string msg) {
    // throw ParseError(peek(), msg);
    std::cout << msg << std::endl;
    // exit(-1);
}
    QueryParser::QueryParser(std::vector<QueryToken> _tokens):tokens(std::move(_tokens)){}
    Query QueryParser::parse() {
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
            }else if (match(QueryTokenType::QDOT)) {
                //if the json file has an object at the root, then we need to select the whole object
                q.insert(new ObjectIndexStep(""));
            }
            else {
                error("");
                advance();
            }
        }
        // q.print();
        return q;
    }