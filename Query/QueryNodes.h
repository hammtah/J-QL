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
    //Input nodes (to add later)
    //Output nodes (to add later)
};
class ArrayIndexStep: public Step {
    int index;
};
class ObjectIndexStep: public Step {
    std::string Key;
};
class Query {
    std::vector<std::unique_ptr<Step>> steps;
};
#endif //JSON_PARSER_NODES_H