//
// Created by taha on 11/30/25.
//

#ifndef JSON_PARSER_PARSER_H
#define JSON_PARSER_PARSER_H
#include "Scanner.h"

class ArrayNode;
class ObjectNode;
class ArrayNode;

class AstNode {
public:
    virtual void show()const=0;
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
    void show()const override;
};
class ObjectNode:public AstNode {
    std::vector<std::pair<std::string,ValueNode*>> members;
public:
    ObjectNode(std::vector<std::pair<std::string,ValueNode*>> _members):members(std::move(_members)){}
    void show()const override {
        if (members.empty()) {
            std::cout << "{}" << std::endl;
            return;
        }
        std::cout << "{" << std::endl;
        for (auto& [k,v]: members) {
            std::cout << "\t\"" << k << "\"" << ": ";
            if (v) v->show();
        }
        std::cout << "}," << std::endl;
    }

};

class ArrayNode:public AstNode {
    std::vector<AstNode*> values;
public:
    ArrayNode(const std::vector<AstNode*>& _values){
        for (auto v: _values) {
            values.push_back(v);
        }
    }
    void show() const override {
        if (values.empty()) {
            std::cout << "[]" << std::endl;
            return;
        }
        std:: cout << "[" << std::endl;
        for (auto v: values) {
            if (v) v->show();
        }
        std::cout << "]," << std::endl;

    };

};

void ValueNode::show()const  {
    std::cout << "\t";
    if (value.getLexeme() != "") std::cout << "\"" << value.getLexeme() << "\"," << std::endl;
    if (object) object->show();
    if (array) array->show();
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

    ObjectNode* object() {
        bool a = match(LEFT_BRACE);
        if (!a) return nullptr;
        //If the object is empty return new object with an empty list of values
        if (match(RIGHT_BRACE)) return new ObjectNode(std::vector<std::pair<std::string,ValueNode*>>());
        auto ob = members();
        bool b = match(RIGHT_BRACE);
        if (!b) return nullptr;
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
            if (peek().getType() == LEFT_BRACE)
                v->setObjectNode(object());
            else if (peek().getType() == LEFT_BRACKET)
                v->setArrayNode(array());
        }
        return v;
    }
    ArrayNode* array() {
        bool a = match(LEFT_BRACKET);
        if (!a) return nullptr;
        //if the array is empty return new array with an empty list of values
        if (match(RIGHT_BRACKET)) return new ArrayNode(std::vector<AstNode*>());
        auto arr = elements();
        bool b = match(RIGHT_BRACKET);
        if (!b) return nullptr;
        return arr;
    }
    ArrayNode* elements() {
        std::vector<AstNode*> values;
        do {
            values.push_back(value());
        }while (match(COMMA));
        if (values.empty()) return nullptr;
        return new ArrayNode(values);
    }

public:
    Parser(std::vector<Token> _tokens):tokens(std::move(_tokens)){}
    AstNode* parse() {
        auto root = value();
        return root;
    }
};
#endif //JSON_PARSER_PARSER_H