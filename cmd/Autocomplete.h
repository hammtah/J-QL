//
// Created by taha on 1/12/26.
//

#ifndef JSON_PARSER_AUTOCOMPLETE_H
#define JSON_PARSER_AUTOCOMPLETE_H
#include <numeric>
#include <string>
#include <vector>

#include "../json/AstNodes.h"
#include <vector>

class Autocomplete {
    //get suggestions based on the uncompleted word and the type of it's parent(object, array..)
    std::vector<SuggestionDTO> getSuggestions(std::string input, NodeSet* result, std::vector<QueryToken> tokens) {
        std::vector<SuggestionDTO> suggestions;
        //Get last element -1 because the last token is always EOF
        auto beforeLast = tokens.at(tokens.size()-2);//uncompleted word
        auto beforeBeforeLast = tokens.at(tokens.size()-3);//delimiter

        // startPos = beforeBeforeLast.getColumn();

        if (beforeBeforeLast.getLexeme() == "." || beforeBeforeLast.getLexeme() == "[\"") {
            // std::vector<std::string> fields;
            std::vector<SuggestionDTO> fields;
            //Get all fields
            for (auto r: *result) {
                // auto keys = r->getObject()->getMembersKeys();
                auto suggestionsDTO = r->getObject()->getSuggestions();
                // std::vector<std::string> keys;
                // for (auto dto: suggestionsDTO) {
                //     keys.push_back(dto.suggestion);
                // }
                // fields.insert(fields.end(), keys.begin(), keys.end());
                fields.insert(fields.end(), suggestionsDTO.begin(), suggestionsDTO.end());
                //new suggestion(key, kind, numberOfElements);
            }
            //Get matching field
            for (auto f: fields) {
                if (f.suggestion.starts_with(beforeLast.getLexeme())) {
                    //TODO: CHECK FOR DUPLICATES
                    suggestions.push_back(f);
                }
            }
        }
        // else if (beforeBeforeLast.getLexeme() == "[") {
        // }
        // else if (is_digits(beforeLast.getLexeme())) {
            // suggestions.push_back("]");
        // }else if (beforeLast.getLexeme() == "\"") {
        //     suggestions.push_back("]");
        // }
        //get suggestions for a normal word (without delimiters) so there are no string matching
        else {
            std::vector<SuggestionDTO> fields;
            //Get all fields
            for (auto r: *result) {
                if (r->getObject() != nullptr) {
                    // auto keys = r->getObject()->getMembersKeys();
                    // fields.insert(fields.end(), keys.begin(), keys.end());
                    auto suggestionsDTO = r->getObject()->getSuggestions();
                    fields.insert(fields.end(), suggestionsDTO.begin(), suggestionsDTO.end());
                }
            }
            suggestions = fields;
        }
        return suggestions;
    }// startPos

public:
    NodeSet* eval(std::string input, AstNode* root) {
        QueryScanner qs(input);
        qs.scanTokens();
        QueryParser qp(qs.getTokens());
        auto query = qp.parse();
        std::unique_ptr<IQueryEvaluator> qe = std::make_unique<DefaultQueryEvaluator>();
        auto a = qe->evaluate(query, root);
        return a;
    }
    //parse the query and get suggestions
    std::vector<SuggestionDTO> suggest(std::string input, AstNode* root) {
            //Parse & Evaluate Query
            QueryScanner qs(input);
            qs.scanTokens();
            auto tokens = qs.getTokens();
            QueryParser qp(tokens);
            auto query = qp.parse();
            std::unique_ptr<IQueryEvaluator> qe = std::make_unique<SuggestionQueryEvaluator>();
            auto result = qe->evaluate(query, root);
            //Get suggestions
            auto suggestions = getSuggestions(input, result, tokens);
            // for (auto s:suggestions) {
            //     std::cout << s << std::endl;
            // }
            return suggestions;
        }

};

#endif //JSON_PARSER_AUTOCOMPLETE_H