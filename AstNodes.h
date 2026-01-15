//
// Created by taha on 12/5/25.
//

#ifndef JSON_PARSER_ASTNODES_H
#define JSON_PARSER_ASTNODES_H
#include "cmd/SuggestionDTO.h"

class ObjectNode;
class ArrayNode;
// class ArrayNode;

// enum Kind{OBJECT, ARRAY, TERMINAL, NOTHING};

class AstNode {
public:
    enum Kind{OBJECT, ARRAY, TERMINAL, NOTHING};
    virtual void show(int indent = 0)const=0;
    static void printIndent(int indent) {
        for (int i = 0; i < indent; i++) std::cout << "  ";
    }
    //Get an array's element
    virtual AstNode* getElement(int index) {
        return nullptr;
    };
    //Get an object member
    virtual AstNode* getMember(std::string key){return nullptr;};
    //Value node specific methods to get object and array
    virtual ObjectNode* getObject(){return nullptr;}
    virtual ArrayNode* getArray(){return nullptr;}
    virtual int getKind(){return NOTHING;}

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
    ValueNode():k(NOTHING), object(nullptr), array(nullptr) {}
    AstNode* getMember(std::string key) {
        return nullptr;
    }
    //Getters
    ObjectNode* getObject() {
        return object;
    }
    ArrayNode* getArray() {
        return array;
    }
    //Setters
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

    virtual int getKind() override {
        return k;
    }
};

class ObjectNode:public AstNode {
    //An object contains members (key:value pairs)
    std::unordered_map<std::string,ValueNode*> members;
public:
    ObjectNode(std::unordered_map<std::string,ValueNode*> _members):members(std::move(_members)){}
    AstNode* getMember(std::string key) override {
        //Key not valid
        if (members.find(key) == members.end()) {
            return nullptr;
        }
        return members[key];
    }
std::vector<std::string> getMembersKeys() {
    std::vector<std::string> keys;
    for (auto& [k, v] : members) {
        keys.push_back(k);
    }
    return keys;
}
    std::unordered_map<std::string,ValueNode*> getMembers() {
        return members;
    }


    void show(int indent) const override{
        // printIndent(indent);
        std::cout << "{\n";

        for (auto& [k, v] : members) {
            printIndent(indent + 1);
            std::cout << "\"" << k << "\": ";
            v->show(indent + 1);
        }

        printIndent(indent);
        std::cout << "}\n";
    }

    virtual int getKind() override {
        return OBJECT;
    }

    std::vector<SuggestionDTO> getSuggestions();

};

class ArrayNode:public AstNode {
    //An array contains a list of elements (values seperated by commas)
    std::vector<ValueNode*> elements;
public:
    ArrayNode(const std::vector<ValueNode*>& _elements){
        for (auto v: _elements) {
            elements.push_back(v);
        }
    }
    AstNode* getMember(std::string key){return nullptr;}
    AstNode* getElement(int index) override {
        return elements[index];
    }
    std::vector<ValueNode*> getElements() {
        return elements;
    }
    void show(int indent) const override {
        // printIndent(indent);
        std::cout << "[\n";

        for (auto v : elements) {
            v->show(indent + 1);
        }

        printIndent(indent);
        std::cout << "]\n";
    }

    virtual int getKind() override {
        return ARRAY;
    }

};

void ValueNode::show(int indent) const {
    // printIndent(indent);

    switch (k) {
        case TERMINAL:
            printIndent(indent);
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

//Get object's members with number of elements and type of each member
std::vector<SuggestionDTO> ObjectNode::getSuggestions() {
    std::vector<SuggestionDTO> suggs;
    for (auto& [k, v] : members) {
        SuggestionDTO dto;
        dto.suggestion = k;//get the key
        dto.type = static_cast<AstNode::Kind>(v->getKind());//get the type
        //Get number of elements if the member is an array
        if (v->getKind() == AstNode::ARRAY) {
            dto.numberOfElements = v->getArray()->getElements().size();
            // dto.numberOfElements = 0;
        } else if (v->getKind() == AstNode::OBJECT) {
            // dto.numberOfElements = 0;
            dto.numberOfElements = v->getObject()->getMembers().size();
        }
        suggs.push_back(dto);
    }
    return suggs;
}
using NodeSet = std::vector<AstNode*>;

#endif //JSON_PARSER_ASTNODES_H