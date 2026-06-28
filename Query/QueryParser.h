//
// Created by taha on 12/19/25.
//

#ifndef JSON_PARSER_QUERYPARSER_H
#define JSON_PARSER_QUERYPARSER_H
#include <vector>
#include "QueryToken.h"
#include "QueryNodes.h"

class QueryParser{

std::vector<QueryToken> tokens;
int start = 0, current = 0;

//Get current token
const QueryToken& peek() const;
//Check the end of file
bool isEnd();
//Advance to next token and return the consumed token
const QueryToken& advance();
const QueryToken& previous() const;
//Check if the current token matches the given type, and advance if so
bool match(QueryTokenType type) ;
//Checks if the current token type matches the given type
bool check(QueryTokenType type) ;

//Triggers error if the given token does not match the current one
void consume(QueryTokenType t, std::string msg) ;
void error(std::string msg) ;
int parseArrayIndex(const std::string& lexeme);
public:
    QueryParser(std::vector<QueryToken> _tokens);
    Query parse(bool allowIncomplete = false);

};
#endif //JSON_PARSER_QUERYPARSER_H