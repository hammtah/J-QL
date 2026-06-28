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
    static bool resultHasArray(const NodeSet& result) {
        for (auto* node : result) {
            if (node != nullptr && node->getArray() != nullptr) {
                return true;
            }
        }
        return false;
    }

    static bool resultHasObject(const NodeSet& result) {
        for (auto* node : result) {
            if (node != nullptr && node->getObject() != nullptr) {
                return true;
            }
        }
        return false;
    }

    static std::vector<SuggestionDTO> collectFieldSuggestions(const NodeSet& result) {
        std::vector<SuggestionDTO> fields;
        std::unordered_set<std::string> seen;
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
    }

    static std::vector<SuggestionDTO> collectStringKeySuggestions(const NodeSet& result) {
        std::vector<SuggestionDTO> keys;
        std::unordered_set<std::string> seen;
        for (auto* node : result) {
            if (node == nullptr || node->getObject() == nullptr) {
                continue;
            }
            for (const auto& dto : node->getObject()->getStringKeySuggestions()) {
                if (seen.insert(dto.suggestion).second) {
                    keys.push_back(dto);
                }
            }
        }
        return keys;
    }

    static std::vector<SuggestionDTO> collectIndexSuggestions(const NodeSet& result) {
        std::vector<SuggestionDTO> indices;
        std::unordered_set<std::string> seen;
        for (auto* node : result) {
            if (node == nullptr || node->getArray() == nullptr) {
                continue;
            }
            for (const auto& dto : node->getArray()->getIndexSuggestions()) {
                if (seen.insert(dto.suggestion).second) {
                    indices.push_back(dto);
                }
            }
        }
        return indices;
    }

    static std::vector<SuggestionDTO> filterPrefix(
        const std::vector<SuggestionDTO>& items,
        const std::string& prefix) {
        if (prefix.empty()) {
            return items;
        }
        std::vector<SuggestionDTO> filtered;
        for (const auto& item : items) {
            if (item.suggestion.starts_with(prefix)) {
                filtered.push_back(item);
            }
        }
        return filtered;
    }

    std::vector<SuggestionDTO> getSuggestions(const NodeSet& result, const std::vector<QueryToken>& tokens) {
        if (tokens.size() < 2 || result.empty()) {
            return {};
        }

        const auto& beforeLast = tokens.at(tokens.size() - 2);
        const QueryToken* beforeBeforeLast = tokens.size() >= 3 ? &tokens.at(tokens.size() - 3) : nullptr;

        const bool arrayIndexContext =
            beforeLast.getType() == QueryTokenType::QLBRACKET ||
            (beforeBeforeLast != nullptr && beforeBeforeLast->getType() == QueryTokenType::QLBRACKET);

        const bool fieldContext =
            beforeBeforeLast != nullptr && beforeBeforeLast->getType() == QueryTokenType::QDOT;

        const bool stringKeyContext =
            beforeBeforeLast != nullptr &&
            beforeBeforeLast->getType() == QueryTokenType::QLBRACKET &&
            beforeLast.getType() == QueryTokenType::QSTRING;

        if (stringKeyContext && resultHasObject(result)) {
            std::string prefix = beforeLast.getLexeme();
            return filterPrefix(collectStringKeySuggestions(result), "[\"" + prefix);
        }

        if (arrayIndexContext && resultHasArray(result)) {
            std::string prefix;
            if (beforeLast.getType() == QueryTokenType::QNUMBER) {
                prefix = "[" + beforeLast.getLexeme();
            }
            return filterPrefix(collectIndexSuggestions(result), prefix);
        }

        if (fieldContext || beforeLast.getType() == QueryTokenType::QIDENTIFIER) {
            return filterPrefix(collectFieldSuggestions(result), beforeLast.getLexeme());
        }

        if (resultHasObject(result)) {
            return collectFieldSuggestions(result);
        }
        if (resultHasArray(result)) {
            return collectIndexSuggestions(result);
        }
        return {};
    }

public:
    std::vector<SuggestionDTO> suggest(const std::string& input, AstNode* root) {
        QueryScanner qs(input);
        qs.scanTokens(true);
        auto tokens = qs.getTokens();
        QueryParser qp(tokens);
        auto query = qp.parse(true);
        SuggestionQueryEvaluator evaluator;
        NodeSet result = evaluator.evaluate(query, root);
        return getSuggestions(result, tokens);
    }
};

#endif //JSON_PARSER_AUTOCOMPLETE_H
