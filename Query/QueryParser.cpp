#include <vector>
#include <limits>
#include "QueryParser.h"
#include "../Error.h"
#include <string>
#include <iostream>

const QueryToken& QueryParser::peek() const {
    return tokens[current];
}

bool QueryParser::isEnd() {
    return check(QueryTokenType::QEOS);
}

const QueryToken& QueryParser::advance() {
    if (!isEnd()) {
        current++;
    }
    return previous();
}

const QueryToken& QueryParser::previous() const {
    if (current == 0) return tokens[0];
    return tokens[current - 1];
}

bool QueryParser::match(QueryTokenType type) {
    if (check(type)) {
        advance();
        return true;
    }
    return false;
}

bool QueryParser::check(QueryTokenType type) {
    return peek().getType() == type;
}

void QueryParser::consume(QueryTokenType t, std::string msg) {
    if (!match(t)) {
        error(msg);
    }
}

void QueryParser::error(std::string msg) {
    throw QueryError(peek(), msg);
}

int QueryParser::parseArrayIndex(const std::string& lexeme) {
    size_t pos = 0;
    long long value = 0;
    try {
        value = std::stoll(lexeme, &pos);
    } catch (const std::exception&) {
        error("invalid array index");
    }
    if (pos != lexeme.size() || value < 0 || value > std::numeric_limits<int>::max()) {
        error("invalid array index");
    }
    return static_cast<int>(value);
}

QueryParser::QueryParser(std::vector<QueryToken> _tokens) : tokens(std::move(_tokens)) {}

Query QueryParser::parse(bool allowIncomplete) {
    Query q;
    while (!isEnd()) {
        if (match(QueryTokenType::QIDENTIFIER)) {
            q.insert(std::make_unique<FieldStep>(previous().getLexeme()));
        } else if (match(QueryTokenType::QLBRACKET)) {
            if (match(QueryTokenType::QNUMBER)) {
                q.insert(std::make_unique<ArrayIndexStep>(parseArrayIndex(previous().getLexeme())));
            } else if (match(QueryTokenType::QSTRING)) {
                q.insert(std::make_unique<ObjectIndexStep>(previous().getLexeme()));
            } else if (match(QueryTokenType::QSTAR)) {
                q.insert(std::make_unique<ArrayAllStep>());
            } else if (!allowIncomplete) {
                error("Expected number, string, or * inside [");
            }
            if (check(QueryTokenType::QRBRACKET)) {
                consume(QueryTokenType::QRBRACKET, "Expected ]");
            } else if (!allowIncomplete) {
                consume(QueryTokenType::QRBRACKET, "Expected ]");
            }
        } else if (match(QueryTokenType::QDOT)) {
            q.insert(std::make_unique<ObjectIndexStep>(""));
        } else {
            error("Unexpected token in query");
        }
    }
    return q;
}
