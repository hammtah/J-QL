//
// Created by taha on 12/5/25.
//

#ifndef JSON_PARSER_ASTNODES_H
#define JSON_PARSER_ASTNODES_H
#include <sstream>

class ArrayNode;
class ObjectNode;
class ArrayNode;

class Error : public std::exception {
    std::string msg;
    Token t;
    public :
    static int errors;
    Error(Token _t, std::string _msg) : msg(std::move(_msg)), t(_t) {
        errors++;
    }

    std::string getMsg() {
        std::ostringstream oss;
        oss << "Error in line " << t.getLine() << " at '" << t.getLexeme() << "' " << msg << std::endl;
        return oss.str();
    }

};
int Error::errors = 0;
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


#endif //JSON_PARSER_ASTNODES_H