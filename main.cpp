#include <iostream>

#include "Helper.h"
#include "Parser.h"
#include "Reader.h"
#include "Scanner.h"
#include "string"
using namespace std;
int main() {
    Reader r("/home/taha/CLionProjects/json-parser/simple.json");
    r.readFile();
    string s = r.getText();
    // std::cout << s;

    //helper array
    vector<string> tokens = {"COMMA", "COLON", "LEFTBRACE", "RIGHTBRACE", "LEFTBRACKET", "RIGHTBRACKET", "NUMBER", "STRING", "TRUE", "FALSE", "NIL", "EOS"};

    // for (auto& token: scanner.getTokens()) {
    //     std::cout << "Token: " << token.getLexeme() << " ("<< tokens[token.getType()] <<")"<< std::endl;
    // }
    // root->show();

    auto start = std::chrono::high_resolution_clock::now();     // start timer
     Scanner scanner(r.getText());
    scanner.scanTokens();
    Parser parser(scanner.getTokens());
    auto root = parser.parse();
     auto end = std::chrono::high_resolution_clock::now();       // end timer

    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    cout << "Scanning & Parsing Execution time: " << duration.count() << "ms" << endl;

    root->show();
    return 0;
}