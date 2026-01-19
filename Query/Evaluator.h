//
// Created by taha on 12/22/25.
//

#ifndef JSON_PARSER_EVALUATOR_H
#define JSON_PARSER_EVALUATOR_H
#include <iostream>
#include <ostream>

#include "QueryNodes.h"
#include "../json/AstNodes.h"

/************Definition***********/
class QueryEvaluator {
public:
    NodeSet* evaluate(Query &q, AstNode *root) ;
    //Evaluate while ignoring the last uncompleted word
    NodeSet* evaluateForSuggestion(Query &q, AstNode *root) ;
};

/************Declaration***********/
NodeSet* QueryEvaluator::evaluate(Query &q, AstNode *root) {
    if (!root) return nullptr;
    NodeSet* a = new NodeSet();
    a->push_back(root);
    NodeSet* b = q.apply(a);
    for (auto i: *b) {
        i->show();
    }
    return b;
}

NodeSet* QueryEvaluator::evaluateForSuggestion(Query &q, AstNode *root) {
    if (!root) return nullptr;
    NodeSet* a = new NodeSet();
    a->push_back(root);
    NodeSet* b = q.applyLastValid(a);
    // for (auto i: *b) {
    //     i->show();
    // }
    return b;
}
#endif //JSON_PARSER_EVALUATOR_H