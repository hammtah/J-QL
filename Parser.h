//
// Created by taha on 11/30/25.
//

#ifndef JSON_PARSER_PARSER_H
#define JSON_PARSER_PARSER_H
#include "Scanner.h"
#include <unordered_map>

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

public:
    ValueNode():object(nullptr), array(nullptr) {}
    void setObjectNode(ObjectNode* _o) {
        object = std::move(_o);
    }
    void setArrayNode(ArrayNode* _a) {
        array = std::move(_a);
    }
    void setToken(Token _t) {
        value = _t;
    }
    void show()const override;
};
class ObjectNode:public AstNode {
    std::unordered_map<std::string,ValueNode*> members;
public:
    ObjectNode(std::unordered_map<std::string, ValueNode*> _members):members(std::move(_members)){}
    void show()const override {
        if (members.empty()) return;
        std::cout << "{" << std::endl;
        for (auto& [k,v]: members) {
            std::cout << "\"" << k << "\"" << ": ";
            if (v) v->show();
        }
        std::cout << "}" << std::endl;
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
        if (!values.empty()) {
            std:: cout << "[" << std::endl;
            for (auto v: values) {
                if (v) v->show();
            }
            std::cout << "]" << std::endl;
        }
    };

};

void ValueNode::show()const  {
    std::cout << value.getLexeme() << std::endl;
    if (object) object->show();
    if (array) array->show();
}

class Parser {
    std::vector<Token> tokens;
    int start = 0, current = 0;

    Token peek() {
        return tokens[current];
    }
    bool isEnd() {
        return (peek().getType() == EOS);
    }
    void advance() {
        if (!isEnd())
            current++;
    }
    Token previous() {
        return tokens[current-1];
    }
    //Checks if the current token type matches the given type, and advance
    bool match(TokenType type) {
        // if (isEnd()) return false;
        advance();
        return previous().getType() == type;
    }

    ObjectNode* object() {
        bool a = match(LEFT_BRACE);
        if (!a) return nullptr;
        auto ob = members();
        bool b = match(RIGHT_BRACE);
        if (!b) return nullptr;
        return ob;
    }
    ObjectNode* members() {
        auto mp = std::unordered_map<std::string, ValueNode*>();
        do {
            bool a = match(STRING);
            std::string lexeme = previous().getLexeme();
            bool b = match(COLON);
            auto v = value();
            // if (!a || !b) return nullptr;
            mp.insert({lexeme, v});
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
        //We have consumed something different from COMMA so we should return it so that we can read it somewhere else
        current --;
        if (values.empty()) return nullptr;
        return new ArrayNode(values);
    }

public:
    Parser(std::vector<Token> _tokens):tokens(std::move(_tokens)){}
    AstNode* parse() {
        // AstNode* root = nullptr;
        // if (peek().getType() == LEFT_BRACE)
        auto root = object();
        // else if (peek().getType() == LEFT_BRACKET)
        //     auto root = array();
        return root;
    }
};
#endif //JSON_PARSER_PARSER_H