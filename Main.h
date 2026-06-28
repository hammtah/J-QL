//
// Created by taha on 1/19/26.
//

#ifndef JSON_PARSER_MAIN_H
#define JSON_PARSER_MAIN_H
#include <iostream>
#include "json/Parser.h"
#include "json/Reader.h"
#include "json/Scanner.h"
#include "string"
#include "Query/Evaluator.h"
#include "Query/QueryParser.h"
#include "Query/QueryScanner.h"
#include "cmd/Autocomplete.h"
#include <replxx.hxx>
#include <algorithm>
#include <cctype>

class Main {
    //Check if a string is a number
        replxx::Replxx rx;
        std::string path;
        std::vector<std::string> tokens = {"COMMA", "COLON", "LEFTBRACE", "RIGHTBRACE", "LEFTBRACKET", "RIGHTBRACKET", "NUMBER", "STRING", "TRUE", "FALSE", "NIL", "EOS"};
        Reader r;
        AstNode* root;
        Autocomplete ac;

    //Helper method to check if a string contains only digits
    bool is_digits(const std::string &str) {
        return std::all_of(str.begin(), str.end(), [](unsigned char c) {
            return ::isdigit(c);
        });
    }

    //Configure replxx for autocompletion
    void configureReplxx() {
        rx.set_word_break_characters(" .[]\"");
        rx.set_completion_callback(
                [this](std::string const& context, int& ctxLen) -> replxx::Replxx::completions_t {
                replxx::Replxx::completions_t completions;
                // auto suggs = this->suggest(context, this->root);
                auto suggs = ac.suggest(context, this->root);
                for (auto &s : suggs) {
                    completions.emplace_back(s.toString(), s.color);
                }
                return completions;

            }
        );
    }

    //Bootstrap the parser by reading the file, scanning and parsing it and calling the configureReplxx method
    void bootstrap() {
        r = Reader(path);
        r.readFile();
        Scanner scanner(r.getText());
        scanner.scanTokens();
        Parser parser(scanner.getTokens());
        root = parser.parse();
        configureReplxx();
    }

    //Evaluate user's input line by calling the QueryEvaluator on it
    void evaluateMain(const std::string& line) {
        QueryScanner qs(line);
        qs.scanTokens();
        // vector<vector<QueryToken>> tt = qs.getTokens();
        // for (auto tokens:tt) {
        auto tokens = qs.getTokens();
        QueryParser qp(tokens);
        auto query = qp.parse();
        std::unique_ptr<IQueryEvaluator> qe = std::make_unique<DefaultQueryEvaluator>();
        qe->evaluate(query, root);
    }

public:
    explicit Main(const std::string& inputPath) : path(inputPath), r(path), root(nullptr) {
        bootstrap();
    }

    int main() {
        while (true) {
            char const* line = rx.input("json> ");
            if (line && line[0] != '\0') {
                if (line=="exit") {
                    return 0;
                }
                evaluateMain(line);
                // string input(line);
                // if (!input.empty()) {
                rx.history_add(line);
                // }
            }else {
            }
        }
        return 0;
    }

};


#endif //JSON_PARSER_MAIN_H