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
#include "cmd/StructureTree.h"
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

    bool evaluate(const std::string& line) {
        QueryScanner qs(line);
        qs.scanTokens();
        auto tokens = qs.getTokens();
        QueryParser qp(tokens);
        auto query = qp.parse();
        DefaultQueryEvaluator evaluator;
        evaluator.evaluate(query, root.get());
        return true;
    }

    void printHelp() const {
        std::cout
            << "Query syntax:\n"
            << "  field           access object member by name\n"
            << "  [0]             array index\n"
            << "  [*]             all array elements\n"
            << "  [\"key\"]         object member by string key\n"
            << "  chain steps     e.g. players[0].player or [*].id\n"
            << "\nMeta-commands:\n"
            << "  print, .        dump the loaded JSON tree\n"
            << "  structure, tree show navigable structure (folder tree)\n"
            << "                  optional depth: structure 3\n"
            << "  help            show this help\n"
            << "  clear           clear the screen\n"
            << "  exit            quit the REPL\n";
    }

    void printTree() const {
        if (root) {
            root->toJson(std::cout);
            std::cout << '\n';
        }
    }

    void printStructure(int maxDepth = -1) const {
        if (root) {
            StructureTree::print(root.get(), std::cout, maxDepth);
        }
    }

    bool tryStructureCommand(const std::string& input) {
        const auto parseDepth = [](const std::string& value) -> int {
            if (value.empty()) {
                return -1;
            }
            try {
                return std::stoi(value);
            } catch (const std::exception&) {
                throw std::runtime_error("Invalid depth: expected a number");
            }
        };

        if (input == "structure" || input == "tree") {
            printStructure();
            return true;
        }
        const std::string structurePrefix = "structure ";
        const std::string treePrefix = "tree ";
        if (input.starts_with(structurePrefix)) {
            printStructure(parseDepth(input.substr(structurePrefix.size())));
            return true;
        }
        if (input.starts_with(treePrefix)) {
            printStructure(parseDepth(input.substr(treePrefix.size())));
            return true;
        }
        return false;
    }

    bool handleMetaCommand(const std::string& input) {
        if (input == "print" || input == ".") {
            printTree();
            return true;
        }
        if (tryStructureCommand(input)) {
            return true;
        }
        if (input == "help") {
            printHelp();
            return true;
        }
        if (input == "clear") {
            rx.clear_screen();
            return true;
        }
        return false;
    }

public:
    explicit Main(const std::string& inputPath) : path(inputPath), r(path) {
        bootstrap();
    }

    int runOnce(const std::string& query) {
        const int errorsBefore = Error::errors;
        try {
            if (!evaluate(query)) {
                return 1;
            }
        } catch (const std::exception& e) {
            std::cout << e.what() << std::endl;
            return 1;
        }
        return Error::errors > errorsBefore ? 1 : 0;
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
            try {
                if (handleMetaCommand(input)) {
                    rx.history_add(input);
                    continue;
                }
                evaluate(input);
            } catch (const std::exception& e) {
                std::cout << e.what() << std::endl;
            }
            rx.history_add(input);
        }
    }
};

#endif //JSON_PARSER_MAIN_H
