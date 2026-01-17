//
// Created by taha on 1/16/26.
//
#include "AstNodes.h"
// #include "ArrayNode.h"
// #include "ObjectNode.h"

/****************AstNode class**************/
    void AstNode::printIndent(int indent) {
        for (int i = 0; i < indent; i++) std::cout << "  ";
    }
    //return nullptr as default behavior if method is not overrided
    //Get an array's element
    AstNode* AstNode::getElement(int index) {return nullptr;}
    //Get an object member
    AstNode* AstNode::getMember(std::string key){return nullptr;}
    //Value node specific methods to get object and array
    ObjectNode* AstNode::getObject(){return nullptr;}
    ArrayNode* AstNode::getArray(){return nullptr;}
    int AstNode::getKind(){return NOTHING;}

/****************ValueNode class**************/
    ValueNode::ValueNode() {
        object = nullptr; array = nullptr;k=NOTHING;
    }
    ValueNode::~ValueNode() {
        delete object;delete array;
    }
    // AstNode* ValueNode::getMember(std::string key) {
    //     return nullptr;
    // }
    //Getters
    ObjectNode* ValueNode::getObject() {
        return object;
    }
    ArrayNode* ValueNode::getArray() {
        return array;
    }
    //Setters
    void ValueNode::setObjectNode(ObjectNode* _o) {
        k = OBJECT;
        object = std::move(_o);
    }
    void ValueNode::setArrayNode(ArrayNode* _a) {
        k = ARRAY;
        array = std::move(_a);
    }
    void ValueNode::setToken(const Token& _t) {
        k = TERMINAL;
        value = _t;
    }
    int ValueNode::getKind() {
        return k;
    };
    AstNode* ValueNode::getMember(std::string key){return nullptr;}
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

/****************ObjectNode class**************/
    ObjectNode::ObjectNode(std::unordered_map<std::string,ValueNode*> _members):members(std::move(_members)){}
    AstNode* ObjectNode::getMember(std::string key) {
        //Key not valid
        if (members.find(key) == members.end()) {
            return nullptr;
        }
        return members[key];
    }
std::vector<std::string> ObjectNode::getMembersKeys() {
    std::vector<std::string> keys;
    for (auto& [k, v] : members) {
        keys.push_back(k);
    }
    return keys;
}
    std::unordered_map<std::string,ValueNode*> ObjectNode::getMembers() {
        return members;
    }
    void ObjectNode::show(int indent) const {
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

    int ObjectNode::getKind() {
        return OBJECT;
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
    // std::vector<SuggestionDTO> getSuggestions();

    ArrayNode::ArrayNode(const std::vector<ValueNode*>& _elements){
        for (auto v: _elements) {
            elements.push_back(v);
        }
    }
    // AstNode* ArrayNode::getMember(std::string key){return nullptr;}
    AstNode* ArrayNode::getElement(int index) {
        return elements[index];
    }
    std::vector<ValueNode*> ArrayNode::getElements() {
        return elements;
    }
    void ArrayNode::show(int indent) const {
        // printIndent(indent);
        std::cout << "[\n";

        for (auto v : elements) {
            v->show(indent + 1);
        }

        printIndent(indent);
        std::cout << "]\n";
    }

    int ArrayNode::getKind() {
        return ARRAY;
    }
