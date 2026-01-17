//
// Created by taha on 12/5/25.
//

#ifndef JSON_PARSER_ASTNODES_H
#define JSON_PARSER_ASTNODES_H

#include "../cmd/SuggestionDTO.h"
#include "Token.h"
#include <vector>
#include <unordered_map>
#include <iostream>
class ObjectNode;
class ArrayNode;
// class ArrayNode;

// enum Kind{OBJECT, ARRAY, TERMINAL, NOTHING};

class AstNode {
public:
    enum Kind{OBJECT, ARRAY, TERMINAL, NOTHING};
    virtual void show(int indent = 0)const=0;
    static void printIndent(int indent);
    //Get an array's element
    virtual AstNode* getElement(int index) ;
    //Get an object member
    virtual AstNode* getMember(std::string key);
    //Value node specific methods to get object and array
    virtual ObjectNode* getObject();
    virtual ArrayNode* getArray();
    virtual int getKind();

};

//A value can be either a terminal, an object or an array
class ValueNode:public AstNode {
    Token value;//string | number | true | false
    ObjectNode* object;
    ArrayNode* array;
    //Nothing means that valuenode does not contain anything
    // enum Kind{OBJECT, ARRAY, TERMINAL, NOTHING};
    Kind k;
public:
    // ValueNode():k(NOTHING), object(nullptr), array(nullptr) {}
    ValueNode();
    virtual ~ValueNode();
    AstNode* getMember(std::string key) ;
    //Getters
    ObjectNode* getObject() ;
    ArrayNode* getArray() ;
    //Setters
    void setObjectNode(ObjectNode* _o);
    void setArrayNode(ArrayNode* _a) ;
    void setToken(const Token& _t) ;
    int getKind() override ;
    void show(int indent = 0) const override;
};

class ObjectNode:public AstNode {
    //An object contains members (key:value pairs)
    std::unordered_map<std::string,ValueNode*> members;
public:
    ObjectNode(std::unordered_map<std::string,ValueNode*> _members);
    AstNode* getMember(std::string key) override;
    std::vector<std::string> getMembersKeys() ;
    std::unordered_map<std::string,ValueNode*> getMembers();
    int getKind() override ;
    std::vector<SuggestionDTO> getSuggestions();
    void show(int indent = 0) const override;
};

class ArrayNode:public AstNode {
    //An array contains a list of elements (values seperated by commas)
    std::vector<ValueNode*> elements;
public:
    ArrayNode(const std::vector<ValueNode*>& _elements);
    // AstNode* getMember(std::string key);
    AstNode* getElement(int index) override ;
    std::vector<ValueNode*> getElements() ;
    void show(int indent) const override;
    int getKind() override;
};

using NodeSet = std::vector<AstNode*>;

#endif //JSON_PARSER_ASTNODES_H