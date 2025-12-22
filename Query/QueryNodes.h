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
    virtual void show()const=0;
    virtual ~Step()=default;
};
class FieldStep: public Step {
    std::string id;
public:
    FieldStep(std::string _id):id(_id){}
    //Input nodes (to add later)
    //Output nodes (to add later)
    void show() const override{
        std::cout << id << std::endl;
    }
};
class ArrayIndexStep: public Step {
    int index;
public:
    ArrayIndexStep(int _index):index(_index){}
    void show() const override{
        std::cout << index<< std::endl;
    }
};
class ObjectIndexStep: public Step {
    std::string key;
public:
    ObjectIndexStep(std::string _key):key(_key){}
    void show() const override {
        std::cout << key<< std::endl;
    }
};
class Query {
    // std::vector<std::unique_ptr<Step>> steps;
    std::vector<Step*> steps;
public:
    void insert(Step* s) {
        steps.push_back(s);
    }
    void print() {
        for (auto i:steps) {
            i->show();
        }
    }
};
#endif //JSON_PARSER_NODES_H