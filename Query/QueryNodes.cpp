#include "QueryNodes.h"

FieldStep::FieldStep(std::string _id) : id(std::move(_id)) {}

NodeSet FieldStep::apply(const NodeSet& input) const {
    NodeSet output;
    if (input.empty()) {
        return output;
    }
    for (AstNode* node : input) {
        if (node != nullptr && node->getObject() != nullptr) {
            output.push_back(node->getObject()->getMember(id));
        } else {
            output.push_back(nullptr);
        }
    }
    return output;
}

ArrayIndexStep::ArrayIndexStep(int _index) : index(_index) {}

NodeSet ArrayIndexStep::apply(const NodeSet& input) const {
    NodeSet output;
    if (input.empty()) {
        return output;
    }
    for (AstNode* node : input) {
        if (node != nullptr && node->getArray() != nullptr) {
            output.push_back(node->getArray()->getElement(index));
        }
    }
    return output;
}

NodeSet ArrayAllStep::apply(const NodeSet& input) const {
    NodeSet output;
    if (input.empty()) {
        return output;
    }
    for (AstNode* node : input) {
        if (node != nullptr && node->getArray() != nullptr) {
            for (auto* element : node->getArray()->getElements()) {
                output.push_back(element);
            }
        }
    }
    return output;
}

ObjectIndexStep::ObjectIndexStep(std::string _key) : key(std::move(_key)) {}

NodeSet ObjectIndexStep::apply(const NodeSet& input) const {
    NodeSet output;
    if (input.empty()) {
        return output;
    }
    for (AstNode* node : input) {
        if (node != nullptr && node->getObject() != nullptr) {
            if (key.empty()) {
                output.push_back(node);
            } else {
                output.push_back(node->getObject()->getMember(key));
            }
        }
    }
    return output;
}

void Query::insert(std::unique_ptr<Step> s) {
    steps.push_back(std::move(s));
}

NodeSet Query::apply(const NodeSet& input) const {
    if (steps.empty()) {
        return {};
    }
    NodeSet output = input;
    for (const auto& step : steps) {
        output = step->apply(output);
    }
    return output;
}

NodeSet Query::applyLastValid(const NodeSet& input) const {
    if (steps.empty()) {
        return {};
    }
    NodeSet output = input;
    for (const auto& step : steps) {
        NodeSet next = step->apply(output);
        for (auto* element : next) {
            if (element != nullptr) {
                output = std::move(next);
                break;
            }
        }
    }
    return output;
}
