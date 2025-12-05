//
// Created by taha on 11/30/25.
//

#ifndef JSON_PARSER_PARSER_H
#define JSON_PARSER_PARSER_H
#include <string.h>
#include <iostream>
#include "Scanner.h"

class ArrayNode;
class ObjectNode;
class ArrayNode;

class Error : public std::exception {
    std::string msg;
    Token t;
    public :
    Error(Token _t, std::string _msg) : msg(std::move(_msg)), t(_t) {
    }

    std::string getMsg() {
        std::ostringstream oss;
        oss << "Error in line " << t.getLine() << " at '" << t.getLexeme() << "' " << msg << std::endl;
        return oss.str();
    }
};
class AstNode {
public:
    virtual void show(int indent = 0)const=0;
    static void printIndent(int indent) {
        for (int i = 0; i < indent; i++) std::cout << "  ";
    }

};

class ValueNode:public AstNode {
    Token value;//string | number | true | false
    ObjectNode* object;
    ArrayNode* array;
    //Nothing means that valuenode does not contain anything
    enum Kind{OBJECT, ARRAY, TERMINAL, NOTHING};
    Kind k;
public:
    ValueNode():k(NOTHING), object(nullptr), array(nullptr) {}

    void setObjectNode(ObjectNode* _o) {
        k = OBJECT;
        object = std::move(_o);
    }
    void setArrayNode(ArrayNode* _a) {
        k = ARRAY;
        array = std::move(_a);
    }
    void setToken(const Token& _t) {
        k = TERMINAL;
        value = _t;
    }
    void show(int indent = 0)const override;
};
class ObjectNode:public AstNode {
    std::vector<std::pair<std::string,ValueNode*>> members;
public:
    ObjectNode(std::vector<std::pair<std::string,ValueNode*>> _members):members(std::move(_members)){}
    void show(int indent) const override{
        printIndent(indent);
        std::cout << "{\n";

        for (auto& [k, v] : members) {
            printIndent(indent + 1);
            std::cout << "\"" << k << "\": ";
            v->show(indent + 1);
        }

        printIndent(indent);
        std::cout << "}\n";
    }


};

class ArrayNode:public AstNode {
    std::vector<ValueNode*> values;
public:
    ArrayNode(const std::vector<ValueNode*>& _values){
        for (auto v: _values) {
            values.push_back(v);
        }
    }
    void show(int indent) const override {
        printIndent(indent);
        std::cout << "[\n";

        for (auto v : values) {
            v->show(indent + 1);
        }

        printIndent(indent);
        std::cout << "]\n";
    }

};

void ValueNode::show(int indent) const {
    printIndent(indent);

    switch (k) {
        case TERMINAL:
            std::cout << value.getLexeme() << std::endl;
            break;

        case OBJECT:
            object->show(indent);
            break;

        case ARRAY:
            array->show(indent);
            break;

        default:
            // printIndent(indent);
            // std::cout << "null" << std::endl;
            break;
    }
}


class Parser {
    std::vector<Token> tokens;
    int start = 0, current = 0;

    const Token& peek() const{
        return tokens[current];
    }
    bool isEnd() {
        return (peek().getType() == EOS);
    }
    //Advance if it is not the end of the file and return the consumed token
    const Token& advance() {
        if (!isEnd()) {
            current++;
        }
        return previous();
    }
    const Token& previous() const{
        if (current == 0) return tokens[0];
        return tokens[current-1];
    }
    //Checks if the current token type matches the given type, and advance if its so
    bool match(TokenType type) {
        if (check(type)) {
            advance();
            return true;
        }
        return false;
    }
    //Checks if the current token type matches the given type
    bool check(TokenType type) {
        return (peek().getType() == type);
    }

    Token consume(TokenType t, std::string msg) {
        if (check(t)) return advance();
        throw Error(peek(), msg);
    }

    ObjectNode* object() {
        bool a = match(LEFT_BRACE);
        if (!a) return nullptr;
        // if (!a) consume(LEFT_BRACE, "Expected {");
        //If the object is empty return new object with an empty list of values
        if (match(RIGHT_BRACE)) return new ObjectNode(std::vector<std::pair<std::string,ValueNode*>>());
        auto ob = members();
        bool b = match(RIGHT_BRACE);
        if (!b) return nullptr;
        // if (!b) consume(RIGHT_BRACE, "Expected }");
        return ob;
    }
    ObjectNode* members() {
        auto mp = std::vector<std::pair<std::string,ValueNode*>>();
        do {
            bool a = match(STRING);
            if (!a) return nullptr;
            std::string lexeme = previous().getLexeme();//get the string value if we had consumed a string, else return nullptr
            bool b = match(COLON);
            if (!b) return nullptr;
            auto v = value();
            mp.push_back({lexeme, v});
        }while (match(COMMA));
        return new ObjectNode(mp);
    }
    //returns the valuenode, it consumes the current token
    ValueNode* value() {
        auto v = new ValueNode();
        if (peek().getType() == STRING || peek().getType() == NUMBER || peek().getType() == NIL || peek().getType() == TRUE || peek().getType() == FALSE) {
            Token t = peek();
            v->setToken(t);
            advance();//Consume token
        }
        else {
            if (peek().getType() == LEFT_BRACE){
                    v->setObjectNode(object());
                }
            else if (peek().getType() == LEFT_BRACKET)
                v->setArrayNode(array());
        }
        return v;
    }
    ArrayNode* array() {
        bool a = match(LEFT_BRACKET);
        if (!a) return nullptr;
        //if the array is empty return new array with an empty list of values
        if (match(RIGHT_BRACKET)) return new ArrayNode(std::vector<ValueNode*>());
        auto arr = elements();
        bool b = match(RIGHT_BRACKET);
        if (!b) return nullptr;
        return arr;
    }
    ArrayNode* elements() {
        std::vector<ValueNode*> values;
        do {
            values.push_back(value());
        }while (match(COMMA));
        if (values.empty()) return nullptr;
        return new ArrayNode(values);
    }

public:
    Parser(std::vector<Token> _tokens):tokens(std::move(_tokens)){}
    AstNode* parse() {
        try {
            auto root = value();
            return root;
        }catch (Error e) {
            std::cout << e.getMsg() << std::endl;
            // return nullptr;
        }
    }
};
#endif //JSON_PARSER_PARSER_H