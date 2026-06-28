#ifndef JSON_PARSER_AUTOCOMPLETE_H
#define JSON_PARSER_AUTOCOMPLETE_H

#include <string>
#include <vector>
#include <unordered_set>

#include "../json/AstNodes.h"
#include "../Query/Evaluator.h"
#include "../Query/QueryParser.h"
#include "../Query/QueryScanner.h"

class Autocomplete {
    std::vector<SuggestionDTO> getSuggestions(const NodeSet& result, const std::vector<QueryToken>& tokens) {
        std::vector<SuggestionDTO> suggestions;
        if (tokens.size() < 2) {
            return suggestions;
        }

        std::unordered_set<std::string> seen;
        auto collectFields = [&]() {
            std::vector<SuggestionDTO> fields;
            for (auto* node : result) {
                if (node == nullptr || node->getObject() == nullptr) {
                    continue;
                }
                for (const auto& dto : node->getObject()->getSuggestions()) {
                    if (seen.insert(dto.suggestion).second) {
                        fields.push_back(dto);
                    }
                }
            }
            return fields;
        };

        if (tokens.size() < 3) {
            return collectFields();
        }

        const auto& beforeLast = tokens.at(tokens.size() - 2);
        const auto& beforeBeforeLast = tokens.at(tokens.size() - 3);

        if (beforeBeforeLast.getLexeme() == "." || beforeBeforeLast.getLexeme() == "[") {
            std::vector<SuggestionDTO> fields;
            for (auto* node : result) {
                if (node == nullptr || node->getObject() == nullptr) {
                    continue;
                }
                for (const auto& dto : node->getObject()->getSuggestions()) {
                    if (seen.insert(dto.suggestion).second) {
                        fields.push_back(dto);
                    }
                }
            }
            for (const auto& field : fields) {
                if (field.suggestion.starts_with(beforeLast.getLexeme())) {
                    suggestions.push_back(field);
                }
            }
        } else {
            suggestions = collectFields();
        }
        return suggestions;
    }

public:
    std::vector<SuggestionDTO> suggest(const std::string& input, AstNode* root) {
        QueryScanner qs(input);
        qs.scanTokens();
        auto tokens = qs.getTokens();
        QueryParser qp(tokens);
        auto query = qp.parse();
        SuggestionQueryEvaluator evaluator;
        NodeSet result = evaluator.evaluate(query, root);
        return getSuggestions(result, tokens);
    }
};

#endif //JSON_PARSER_AUTOCOMPLETE_H

//#endif //JSON_PARSER_AUTOCOMPLETE_H