#ifndef JSON_PARSER_MAIN_H
#define JSON_PARSER_MAIN_H

#include <iostream>
#include <memory>
#include <string>
#include "json/Parser.h"
#include "json/Reader.h"
#include "json/Scanner.h"
#include "Query/Evaluator.h"
#include "Query/QueryParser.h"
#include "Query/QueryScanner.h"
#include "cmd/Autocomplete.h"
#include "Error.h"
#include <replxx.hxx>

class Main {
    replxx::Replxx rx;
    std::string path;
    Reader r;
    std::unique_ptr<AstNode> root;
    Autocomplete ac;

    void configureReplxx() {
        rx.set_word_break_characters(" .[]\"");
        rx.set_completion_callback(
            [this](std::string const& context, int& ctxLen) -> replxx::Replxx::completions_t {
                replxx::Replxx::completions_t completions;
                auto suggs = ac.suggest(context, root.get());
                for (auto& s : suggs) {
                    completions.emplace_back(s.toString(), s.color);
                }
                return completions;
            }
        );
    }

    void bootstrap() {
        r = Reader(path);
        r.readFile();
        Scanner scanner(r.getText());
        scanner.scanTokens();
        Parser parser(scanner.getTokens());
        root = parser.parse();
        configureReplxx();
    }

    void evaluateMain(const std::string& line) {
        try {
            QueryScanner qs(line);
            qs.scanTokens();
            auto tokens = qs.getTokens();
            QueryParser qp(tokens);
            auto query = qp.parse();
            DefaultQueryEvaluator evaluator;
            evaluator.evaluate(query, root.get());
        } catch (Error& e) {
            std::cout << e.getMsg() << std::endl;
        }
    }

public:
    explicit Main(const std::string& inputPath) : path(inputPath), r(path) {
        bootstrap();
    }

    int main() {
        while (true) {
            const char* line = rx.input("json> ");
            if (line == nullptr) {
                return 0;
            }
            std::string input(line);
            if (input.empty()) {
                continue;
            }
            if (input == "exit") {
                return 0;
            }
            evaluateMain(input);
            rx.history_add(input);
        }
    }
};

#endif //JSON_PARSER_MAIN_H
