#ifndef JSON_PARSER_NODES_H
#define JSON_PARSER_NODES_H

#include <memory>
#include <string>
#include <vector>
#include "../json/AstNodes.h"

class Step {
public:
    virtual ~Step() = default;
    virtual NodeSet apply(const NodeSet& input) const = 0;
};

class FieldStep : public Step {
    std::string id;
public:
    explicit FieldStep(std::string _id);
    NodeSet apply(const NodeSet& input) const override;
};

class ArrayIndexStep : public Step {
    int index;
public:
    explicit ArrayIndexStep(int _index);
    NodeSet apply(const NodeSet& input) const override;
};

class ArrayAllStep : public Step {
public:
    NodeSet apply(const NodeSet& input) const override;
};

class ObjectIndexStep : public Step {
    std::string key;
public:
    explicit ObjectIndexStep(std::string _key);
    NodeSet apply(const NodeSet& input) const override;
};

class Query {
    std::vector<std::unique_ptr<Step>> steps;
public:
    void insert(std::unique_ptr<Step> s);
    NodeSet apply(const NodeSet& input) const;
    NodeSet applyLastValid(const NodeSet& input) const;
};

#endif //JSON_PARSER_NODES_H
