//
// Created by taha on 12/22/25.
//

#ifndef JSON_PARSER_EVALUATOR_H
#define JSON_PARSER_EVALUATOR_H
#include <iostream>
#include <ostream>

#include "QueryNodes.h"
#include "../AstNodes.h"

class QueryEvaluator {
public:
    NodeSet* evaluate(Query &q, AstNode *root) {
        if (!root) return nullptr;
        NodeSet* a = new NodeSet();
        a->push_back(root);
        NodeSet* b = q.apply(a);
        for (auto i: *b) {
            i->show();
        }
        return b;
        // for (AstNode * i: *b) {
        //     i->show();
        // }
        // std::cout << "hll";
    }
};
#endif //JSON_PARSER_EVALUATOR_H