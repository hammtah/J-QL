//
// Created by taha on 12/18/25.
//

#ifndef JSON_PARSER_NODES_H
#define JSON_PARSER_NODES_H
#include <vector>
#include <string>
#include <memory>
#include "../json/AstNodes.h"
class Step {
public:
    // virtual void show()const=0;
    virtual ~Step()=default;
    virtual NodeSet* apply(NodeSet* input)const=0;
};

class FieldStep: public Step {
    std::string id;

public:
    FieldStep(std::string _id);

    NodeSet* apply(NodeSet* input)const override;
};


class ArrayIndexStep: public Step {
    int index;
public:
    ArrayIndexStep(int _index);

    NodeSet* apply(NodeSet* input)const ;
    // void show() const override{
    //     std::cout << index<< std::endl;
    // }
};

//get all elements from array [*]
class ArrayAllStep: public Step {
public:

    NodeSet* apply(NodeSet* input)const ;
    // void show() const override{
    //     std::cout << index<< std::endl;
    // }
};

class ObjectIndexStep: public Step {
    std::string key;
public:
    ObjectIndexStep(std::string _key);
    NodeSet* apply(NodeSet* input)const ;
    // void show() const override {
    //     std::cout << key<< std::endl;
    // }
};


class Query {
    // std::vector<std::unique_ptr<Step>> steps;
    std::vector<Step*> steps;
public:
    void insert(Step* s);
    //If the query is wrong, the result will be null
    //example: [0].nam => result = null (no field named 'nam')
    NodeSet* apply(NodeSet* input) ;
    //get the result of the last valid step(if the query is wrong the result will be the result of the valid part)
    //example: [0].nam => result = the elements of [0]
    NodeSet* applyLastValid(NodeSet* input) ;
};
#endif //JSON_PARSER_NODES_H