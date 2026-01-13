#include <iostream>

#include "Parser.h"
#include "Reader.h"
#include "Scanner.h"
#include "string"
#include "Query/Evaluator.h"
#include "Query/QueryParser.h"
#include "Query/QueryScanner.h"
#include "cmd/Autocomplete.h"
using namespace std;
// void test(std::string input, NodeSet* ev, std::vector<QueryToken> tokens) ;
void suggest(std::string input, AstNode* root);

int main(int argc, char** argv) {
    std::string path = "/home/taha/CLionProjects/json-parser/simple.json";
    if (argv[1]) path = argv[1];
    // Reader r("/home/taha/CLionProjects/json-parser/simple.json");
    Reader r(path);
    r.readFile();
    string s = r.getText();

    //helper array
    vector<string> tokens = {"COMMA", "COLON", "LEFTBRACE", "RIGHTBRACE", "LEFTBRACKET", "RIGHTBRACKET", "NUMBER", "STRING", "TRUE", "FALSE", "NIL", "EOS"};

    // for (auto& token: scanner.getTokens()) {
    //     std::cout << "Token: " << token.getLexeme() << " ("<< tokens[token.getType()] <<")"<< std::endl;
    // }
    // root->show();

    auto start = std::chrono::high_resolution_clock::now();     // start timer
    Scanner scanner(r.getText());
    scanner.scanTokens();
    // scanner.printTokens();
    Parser parser(scanner.getTokens());
    AstNode* root;
    // try {
    //     auto end = std::chrono::high_resolution_clock::now();       // end timer
    root = parser.parse();
    //     auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    //     cout << "\nScanning & Parsing Execution time: " << duration.count() << "ms" << endl;
    //     // if (root) root->show();
    // }catch (std::runtime_error e) {
    //     std::cerr << e.what() << std::endl;
    // }

        std::string input;
    while (input != "exit") {
        std::cout << "\n$>";
        std::getline(std::cin, input);
        QueryScanner qs(input);
        qs.scanTokens();
        // vector<vector<QueryToken>> tt = qs.getTokens();
        // for (auto tokens:tt) {
        auto tokens = qs.getTokens();
            QueryParser qp(tokens);
            auto query = qp.parse();
            QueryEvaluator qe;
            auto ev = qe.evaluate(query, root);
        // test(input, ev, tokens);
        suggest(input, root);
        // Autocomplete a ;
        // auto suggs = a.getSuggestions(input, root);
        // for (auto s: suggs) {
        //     std::cout << s << std::endl;
        // }
        // }
    }
    // if (root) root->show();
    return 0;
}

//get suggestions based on the uncompleted word and the type of it's parent(object, array..)
vector<string> getSuggestions(std::string input, NodeSet* result, std::vector<QueryToken> tokens) {
    vector<string> suggestions;
    //Get last element -1 because the last token is always EOF
    auto beforeLast = tokens.at(tokens.size()-2);
    auto beforeBeforeLast = tokens.at(tokens.size()-3);

    if (beforeBeforeLast.getLexeme() == "." || beforeBeforeLast.getLexeme() == "[\"") {
        std::vector<std::string> fields;
        //Get all fields
        for (auto r: *result) {
            fields = r->getObject()->getMembersKeys();
        }
        //Get matching field
        for (auto f: fields) {
            if (f.starts_with(beforeLast.getLexeme())) {
                suggestions.push_back(f);
            }
        }
    }else if (beforeBeforeLast.getLexeme() == "[") {

    }
    return suggestions;
}

//parse the query and get suggestions
void suggest(std::string input, AstNode* root) {
    //Parse & Evaluate Query
    QueryScanner qs(input);
    qs.scanTokens();
    auto tokens = qs.getTokens();
    QueryParser qp(tokens);
    auto query = qp.parse();
    QueryEvaluator qe;
    auto result = qe.evaluateForSuggestion(query, root);
    //Get suggestions
    auto suggestions = getSuggestions(input, result, tokens);
    for (auto s:suggestions) {
        std::cout << s << std::endl;
    }
}
