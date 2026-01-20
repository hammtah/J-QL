//
// Created by taha on 12/22/25.
//

#ifndef JSON_PARSER_EVALUATOR_H
#define JSON_PARSER_EVALUATOR_H
#include <iostream>
#include <ostream>

#include "QueryNodes.h"
#include "../json/AstNodes.h"

class IQueryEvaluator {
public:
    virtual NodeSet* evaluate(Query &q, AstNode *root) = 0;
};

class DefaultQueryEvaluator : public IQueryEvaluator {
    NodeSet* evaluate(Query &q, AstNode *root) override{
        if (!root) return nullptr;
        NodeSet* a = new NodeSet();
        a->push_back(root);
        NodeSet* b = q.apply(a);
        for (auto i: *b) {
            if (i) i->show();
        }
        return b;
    }
};

class SuggestionQueryEvaluator : public IQueryEvaluator {
    NodeSet* evaluate(Query &q, AstNode *root) {
        if (!root) return nullptr;
        NodeSet* a = new NodeSet();
        a->push_back(root);
        NodeSet* b = q.applyLastValid(a);
        // for (auto i: *b) {
        //     i->show();
        // }
        return b;
    }
};

#endif //JSON_PARSER_EVALUATOR_H