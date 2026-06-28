#ifndef JSON_PARSER_EVALUATOR_H
#define JSON_PARSER_EVALUATOR_H

#include <iostream>
#include "QueryNodes.h"
#include "../json/AstNodes.h"

class IQueryEvaluator {
public:
    virtual ~IQueryEvaluator() = default;
    virtual NodeSet evaluate(Query& q, AstNode* root) = 0;
};

class DefaultQueryEvaluator : public IQueryEvaluator {
public:
    NodeSet evaluate(Query& q, AstNode* root) override {
        if (!root) {
            return {};
        }
        NodeSet input{root};
        NodeSet result = q.apply(input);
        for (auto* node : result) {
            if (node) {
                node->toJson(std::cout);
                std::cout << '\n';
            }
        }
        return result;
    }
};

class SuggestionQueryEvaluator : public IQueryEvaluator {
public:
    NodeSet evaluate(Query& q, AstNode* root) override {
        if (!root) {
            return {};
        }
        NodeSet input{root};
        return q.applyLastValid(input);
    }
};

#endif //JSON_PARSER_EVALUATOR_H
