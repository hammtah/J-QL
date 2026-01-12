//
// Created by taha on 12/18/25.
//

#ifndef JSON_PARSER_NODES_H
#define JSON_PARSER_NODES_H
#include <vector>
#include <string>
#include <memory>
class Step {
public:
    // virtual void show()const=0;
    virtual ~Step()=default;
    virtual NodeSet* apply(NodeSet* input)const=0;
};

class FieldStep: public Step {
    std::string id;

public:
    FieldStep(std::string _id):id(_id){}

    NodeSet* apply(NodeSet* input)const override {
        NodeSet* output = new NodeSet();
        if(input->empty()) return output;
        for (AstNode* node: *input) {
            //The FieldStep get elements just from objects, so we should extract the object from the node
            if (node->getObject() != nullptr) {
                output->push_back(node->getObject()->getMember(id));
            }else {
                //error, cannot extract field from a non object
            }
        }
        return output;
    }
};


class ArrayIndexStep: public Step {
    int index;
public:
    ArrayIndexStep(int _index):index(_index){}

    NodeSet* apply(NodeSet* input)const {
        NodeSet* output = new NodeSet();
        if(input->empty()) return output;
        for (AstNode* node: *input) {
            if (node->getArray() != nullptr)
                output->push_back(node->getArray()->getElement(index));
            else{}
            //error, cannot extract element from a non array
        }
        return output;
    }
    // void show() const override{
    //     std::cout << index<< std::endl;
    // }
};

//get all elements from array [*]
class ArrayAllStep: public Step {
public:

    NodeSet* apply(NodeSet* input)const {
        NodeSet* output = new NodeSet();
        if(input->empty()) return output;
        for (AstNode* node: *input) {
            if (node->getArray() != nullptr) {
                auto elements = node->getArray()->getElements();
                for (auto e: elements) {
                    output->push_back(e);
                }
            }
            else{}
            //error, cannot extract element from a non array
        }
        return output;
    }
    // void show() const override{
    //     std::cout << index<< std::endl;
    // }
};

class ObjectIndexStep: public Step {
    std::string key;
public:
    ObjectIndexStep(std::string _key):key(_key){}
    NodeSet* apply(NodeSet* input)const {
        NodeSet* output = new NodeSet();
        if(input->empty()) return output;
        for (AstNode* node: *input) {
            //The FieldStep get elements just from objects, so we should extract the object from the node
            if (node->getObject() != nullptr) {
                output->push_back(node->getObject()->getMember(key));
            }else {
                //error, cannot extract field from a non object
            }
        }
        return output;
    }
    // void show() const override {
    //     std::cout << key<< std::endl;
    // }
};


class Query {
    // std::vector<std::unique_ptr<Step>> steps;
    std::vector<Step*> steps;
public:
    void insert(Step* s) {
        steps.push_back(s);
    }
    NodeSet* apply(NodeSet* input) {
        NodeSet* output = input;
        if(steps.empty()) return new NodeSet();
        for (auto s: steps) {
        // Step* s = steps.front();
            output = s->apply(output);
        }
        return output;
    }
};
#endif //JSON_PARSER_NODES_H