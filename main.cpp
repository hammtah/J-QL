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
            qe.evaluate(query, root);
        Autocomplete a ;
        auto suggs = a.getSuggestions(input, root);
        for (auto s: suggs) {
            std::cout << s << std::endl;
        }
        // }
    }
    // if (root) root->show();
    return 0;
}

void runJql() {
    QueryScanner qs("input");
    qs.scanTokens();
    QueryParser qp(qs.getTokens());
    auto query = qp.parse();
    QueryEvaluator qe;
    qe.evaluate(query, nullptr);
}