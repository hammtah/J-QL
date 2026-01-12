//
// Created by taha on 1/12/26.
//

#ifndef JSON_PARSER_AUTOCOMPLETE_H
#define JSON_PARSER_AUTOCOMPLETE_H
#include <numeric>
#include <string>
#include <vector>

#include "../AstNodes.h"

class Autocomplete {
    public: std::vector<std::string> getSuggestions(std::string input, AstNode* root) {
        std::vector<std::string> suggs;
        auto result = eval(input, root);
        //Object
        if( input.ends_with(".") || input.ends_with("[\"") ) {
            for (auto r: *result) {
                auto fields = r->getObject()->getMembersKeys();
                suggs = fields;
            }
        }
        else if( input.ends_with("[") ){
            for (auto r: *result) {
                // std::vector<int> v(r->getArray()->getElements().size());
                auto size = r->getArray()->getElements().size();
                for (int i = 0; i < size; i++) {
                    suggs.push_back(std::to_string(i));
                }
            }
        }
        // else{
            // suggs = complete(q);
        // }
        return suggs;
    }
private: NodeSet* eval(std::string input, AstNode* root) {
        QueryScanner qs(input);
        qs.scanTokens();
        QueryParser qp(qs.getTokens());
        auto query = qp.parse();
        QueryEvaluator qe;
        auto a = qe.evaluate(query, root);
        return a;
    }
};
#endif //JSON_PARSER_AUTOCOMPLETE_H