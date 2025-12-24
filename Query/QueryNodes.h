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
        // for (AstNode* node: *input) {
            if(input->empty()) return output;
            AstNode* node = input->front();
            // if(node->){
                if (node->getObject() != nullptr)
                    node = node->getObject();
                auto aa = node->getMember(id);
                // else if (node->getArray() != nullptr)
                //     node = node->getArray();

                output->push_back(aa);
            // }
            // node->getMember(id)->show();
            // node->show();
        // }
        return output;
    }
    //Input nodes (to add later)
    //Output nodes (to add later)
    // void show() const override{
    //     std::cout << id << std::endl;
    // }
};
class ArrayIndexStep: public Step {
    int index;
public:
    ArrayIndexStep(int _index):index(_index){}
    NodeSet* apply(NodeSet* input)const {
        NodeSet* output = new NodeSet();
        // for (AstNode* node: *input) {
        if(input->empty()) return output;
        AstNode* node = input->front();
        // if(node->){
        // if (node->getObject() != nullptr)
        if (node->getArray() != nullptr)
            node = node->getArray();
        //     node = node->getObject();
        auto aa = node->getElement(index);

        output->push_back(aa);
        // }
        // node->getMember(id)->show();
        // node->show();
        // }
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
    NodeSet* apply(NodeSet* input)const {return nullptr;}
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
        if(steps.empty()) return output;
        for (auto s: steps) {
        // Step* s = steps.front();
            output = s->apply(output);
        }
        return output;
    }
    // void print() {
    //     for (auto i:steps) {
    //         i->show();
    //     }
    // }
};
#endif //JSON_PARSER_NODES_H