//
// Created by taha on 12/5/25.
//

#ifndef JSON_PARSER_ASTNODES_H
#define JSON_PARSER_ASTNODES_H
class ValueNode;
class AstNode {
public:
    virtual ~AstNode() = default;

    virtual void show(int indent = 0)const=0;
    // virtual AstNode* get(const std::string& key) {
    //     throw std::runtime_error("Not implemented");
    //     return nullptr;
    // }
    // virtual AstNode* getValue() {
    //     throw std::runtime_error("Not implemented");
    //     return this;
    // }

    // virtual AstNode* operator->() {
    //     return this;
    // }
    // virtual std::string getLexeme() {
    //     throw std::runtime_error("Not implemented");
    //     return "";
    // }
    // virtual AstNode* get(int i) {
    //     throw std::runtime_error("Not implemented");
    //     return nullptr;
    // }
    // virtual  std::vector<AstNode*> get(int s, int f) {
    //     throw std::runtime_error("Not implemented");
    //     return {};
    // }
    // virtual AstNode* getNode(const std::string& key);
    static void printIndent(int indent) {
        for (int i = 0; i < indent; i++) std::cout << "  ";
    }

};

class ObjectNode:public AstNode {
    //An object contains members (key:value pairs)
    std::unordered_map<std::string,ValueNode*> members;
public:
    ObjectNode(std::unordered_map<std::string,ValueNode*> _members):members(std::move(_members)){}
    void show(int indent) const override;
    AstNode* get(const std::string& key) ;
};

// class ArrayNode:public AstNode {
//     //An array contains a list of elements (values seperated by commas)
//     std::vector<AstNode*> elements;
// public:
//     ArrayNode(const std::vector<AstNode*>& _elements){
//         for (auto v: _elements) {
//             elements.push_back(v);
//         }
//     }
//     void show(int indent) const override {
//         printIndent(indent);
//         std::cout << "[\n";
//
//         for (auto v : elements) {
//             v->show(indent + 1);
//         }
//
//         printIndent(indent);
//         std::cout << "]\n";
//     }
//
//     AstNode* get(int i) override{
//         // if (i >= elements.size()) return nullptr;
//         if (i == -1) return elements[elements.size()-1]->getValue();
//         return elements[i]->getValue();
//     }
//     std::vector<AstNode*> get(int s, int f) {
//         if (s > f) throw std::runtime_error("Invalid range");
//         auto a = std::vector<AstNode*>(elements.begin()+s, elements.begin()+f);
//         for (int i = 0; i < a.size(); i++) {
//             a[i] = a[i]->getValue();
//         }
//         return a;
//     }
// };


//A value can be either a terminal, an object or an array
class ValueNode:public AstNode {
public:
    Token value;//string | number | true | false
    ObjectNode* object;
    AstNode* array;
    //Nothing means that valuenode does not contain anything
    enum Kind{OBJECT, ARRAY, TERMINAL, NOTHING};
    Kind k;
    ValueNode():k(NOTHING), object(nullptr), array(nullptr) {}

    //Setters
    void setObjectNode(ObjectNode* _o) {
        k = OBJECT;
        object = _o;
    }
    // void setArrayNode(ArrayNode* _a) {
    //     k = ARRAY;
    //     array = _a;
    // }
    void setToken(const Token& _t) {
        k = TERMINAL;
        value = _t;
    }

    AstNode* operator->() {
        return getValue();
    }
    AstNode* getValue()  {
        switch (k) {
            case OBJECT:
                return object;
            case ARRAY:
                return array;

        }
        return this;
    }
    std::string getLexeme() {
        return value.getLexeme();
    }

    // ObjectNode* getObject() {
    //     return object;
    // }
    // ArrayNode* getArray() {
    //     return array;
    // }

    void show(int indent = 0)const override;
};


void ValueNode::show(int indent) const {
    printIndent(indent);

    switch (k) {
        case TERMINAL:
            // std::cout << value.getLexeme() << std::endl;
            value.show();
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


void ObjectNode::show(int indent) const {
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

AstNode* ObjectNode::get(const std::string& key) {
    return members[key]->getValue();
}

#endif //JSON_PARSER_ASTNODES_H