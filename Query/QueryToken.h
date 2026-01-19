//
// Query token types and class for the query language scanner
//

#ifndef JSON_PARSER_QUERYTOKEN_H
#define JSON_PARSER_QUERYTOKEN_H

#include <string>
#include <ostream>

enum QueryTokenType {
    QNUMBER,
    QIDENTIFIER,
    QSTRING,
    QLBRACKET,
    QRBRACKET,
    QDOT,
    QSTAR,
    QEOS // end of stream
};

inline static const char* QueryTokenTypeNames[] = {
    "NUMBER",
    "IDENTIFIER",
    "STRING",
    "LBRACKET",
    "RBRACKET",
    "DOT",
    "QSTAR",
    "EOS"
};

class QueryToken {
    QueryTokenType type{};
    std::string lexeme;
    int line{};
    int column{};
public:
    QueryToken() = default;
    QueryToken(QueryTokenType t, std::string lx, int ln, int col)
        : type(t), lexeme(std::move(lx)), line(ln), column(col) {}

    QueryTokenType getType() const { return type; }
    const std::string& getLexeme() const { return lexeme; }
    int getLine() const { return line; }
    int getColumn() const { return column; }

    friend std::ostream& operator<<(std::ostream& os, const QueryToken& tok) {
        os << "Lexeme: " << tok.lexeme
           << " | Type: " << QueryTokenTypeNames[tok.type]
           << " | Line: " << tok.line
           << " | Column: " << tok.column
           << std::endl;
        return os;
    }
};

#endif // JSON_PARSER_QUERYTOKEN_H
