//
// Created by taha on 1/16/26.
//


#include "Scanner.h"


    //Add token to recognized token list
    void Scanner::addToken(TokenType _type, const std::string& _lexeme) {
        tokens.push_back(Token(_type, _lexeme, line, column));
    }
    //Check the end of file
    bool Scanner::isEnd() const {
        return current >= text.size();
    }
    //Ignore spaces and increments line number
    void Scanner::ignoreSpaces() {
        while (std::isspace(static_cast<unsigned char>(peek())) && !isEnd()) {
            if (peek() == '\n') {
                line++;
            }
            advance();
        }
        start = current;
    }

    void Scanner::appendUtf8(std::string& out, unsigned int codepoint) {
        if (codepoint <= 0x7F) {
            out.push_back(static_cast<char>(codepoint));
        } else if (codepoint <= 0x7FF) {
            out.push_back(static_cast<char>(0xC0 | (codepoint >> 6)));
            out.push_back(static_cast<char>(0x80 | (codepoint & 0x3F)));
        } else if (codepoint <= 0xFFFF) {
            out.push_back(static_cast<char>(0xE0 | (codepoint >> 12)));
            out.push_back(static_cast<char>(0x80 | ((codepoint >> 6) & 0x3F)));
            out.push_back(static_cast<char>(0x80 | (codepoint & 0x3F)));
        } else if (codepoint <= 0x10FFFF) {
            out.push_back(static_cast<char>(0xF0 | (codepoint >> 18)));
            out.push_back(static_cast<char>(0x80 | ((codepoint >> 12) & 0x3F)));
            out.push_back(static_cast<char>(0x80 | ((codepoint >> 6) & 0x3F)));
            out.push_back(static_cast<char>(0x80 | (codepoint & 0x3F)));
        }
    }

    bool Scanner::parseHexDigit(unsigned int& value) {
        if (isEnd()) {
            return false;
        }
        const unsigned char c = static_cast<unsigned char>(peek());
        if (c >= '0' && c <= '9') {
            value = value * 16 + (c - '0');
        } else if (c >= 'a' && c <= 'f') {
            value = value * 16 + (c - 'a' + 10);
        } else if (c >= 'A' && c <= 'F') {
            value = value * 16 + (c - 'A' + 10);
        } else {
            return false;
        }
        advance();
        return true;
    }

    bool Scanner::parseUnicodeEscape(std::string& out) {
        unsigned int codeUnit = 0;
        for (int i = 0; i < 4; ++i) {
            if (!parseHexDigit(codeUnit)) {
                return false;
            }
        }

        if (codeUnit >= 0xD800 && codeUnit <= 0xDBFF) {
            if (peek() != '\\' || current + 1 >= text.size() || text[current + 1] != 'u') {
                return false;
            }
            advance();
            advance();
            unsigned int lowUnit = 0;
            for (int i = 0; i < 4; ++i) {
                if (!parseHexDigit(lowUnit)) {
                    return false;
                }
            }
            if (lowUnit < 0xDC00 || lowUnit > 0xDFFF) {
                return false;
            }
            const unsigned int codepoint = 0x10000
                + ((codeUnit - 0xD800) << 10)
                + (lowUnit - 0xDC00);
            appendUtf8(out, codepoint);
            return true;
        }

        if (codeUnit >= 0xDC00 && codeUnit <= 0xDFFF) {
            return false;
        }

        appendUtf8(out, codeUnit);
        return true;
    }

    void Scanner::parseString() {
        std::string temp;
        advance();
        while (peek() != '"' && !isEnd()) {
            const unsigned char c = static_cast<unsigned char>(peek());
            if (c == '\\') {
                advance();
                if (isEnd()) {
                    error();
                    return;
                }
                switch (peek()) {
                    case '"':
                        temp.push_back('"');
                        break;
                    case '\\':
                        temp.push_back('\\');
                        break;
                    case '/':
                        temp.push_back('/');
                        break;
                    case 'b':
                        temp.push_back('\b');
                        break;
                    case 'f':
                        temp.push_back('\f');
                        break;
                    case 'n':
                        temp.push_back('\n');
                        break;
                    case 'r':
                        temp.push_back('\r');
                        break;
                    case 't':
                        temp.push_back('\t');
                        break;
                    case 'u':
                        advance();
                        if (!parseUnicodeEscape(temp)) {
                            error();
                            return;
                        }
                        continue;
                    default:
                        error();
                        return;
                }
            } else {
                if (c < 0x20) {
                    error();
                    return;
                }
                temp.push_back(static_cast<char>(c));
            }
            advance();
        }
        if (isEnd()) {
            error();
            return;
        }
        addToken(STRING, temp);
        advance();
    }

    void Scanner::parseNum() {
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
                if (isEnd() || !std::isdigit(static_cast<unsigned char>(peek()))) { error(); return; }
                while (!isEnd() && std::isdigit(static_cast<unsigned char>(peek()))) {
                    num.push_back(peek());
                    advance();
                }
            }

            // fraction part
            if (!isEnd() && peek() == '.') {
                num.push_back('.');
                advance();
                if (isEnd() || !std::isdigit(static_cast<unsigned char>(peek()))) { error(); return; }
                while (!isEnd() && std::isdigit(static_cast<unsigned char>(peek()))) {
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
                if (isEnd() || !std::isdigit(static_cast<unsigned char>(peek()))) { error(); return; }
                while (!isEnd() && std::isdigit(static_cast<unsigned char>(peek()))) {
                    num.push_back(peek());
                    advance();
                }
            }

            addToken(NUMBER, num);
    }

    //Check if a keyword(true,false,null) has reached its end
    bool Scanner::endsKeyword(const std::string& keyword) const{
        return ( (current + keyword.length() >= text.size()) || ( text[current + keyword.length()]==',' || text[current + keyword.length()]==']' || text[current + keyword.length()]=='}' || std::isspace(static_cast<unsigned char>(text[current + keyword.length()])) ));
    }
    void Scanner::scanToken() {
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
            case '\0':
                break;
            default:
                //unrecognized token
                error();
                advance();
                break;
        }

    }

    void Scanner::error() {
        throw ScannError(peek(), line, column);
    }
    char Scanner::peek() const {
        if (isEnd()) return '\0';
        return text[current];
    }
    void Scanner::advance(int i) {
        current+=i;
        incrementColumn();
    }
    void Scanner::incrementColumn() {
        (peek() == '\n') ? column = 1 : column++;
    }

    Scanner::Scanner(std::string _text):text(std::move(_text)){}

    void Scanner::scanTokens() {
        while (!isEnd()) {
            start = current;
            try {
                scanToken();
            }catch (Error& e) {
                std::cout << e.getMsg() << std::endl;
                advance();
            }
        }
        tokens.push_back(Token(TokenType::EOS, "", line, 0));
    }

    const std::vector<Token>& Scanner::getTokens() const{return tokens;}

    void Scanner::printTokens() {
        for (auto& t: tokens) {
            std::cout << t;
        }
    }
