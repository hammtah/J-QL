#include <iostream>

#include "Helper.h"
#include "Parser.h"
#include "Reader.h"
#include "Scanner.h"
#include "string"

using namespace std;
int main(int argc, char** argv) {
     std::string path = "/home/taha/CLionProjects/json-parser/simple.json";
    if (argv[1]) path = argv[1];
    // Reader r("/home/taha/CLionProjects/json-parser/simple.json");
    Reader r(path);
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
    // scanner.printTokens();
    Parser parser(scanner.getTokens());
 AstNode* root;
    try {
      root = parser.parse();
    }catch (std::runtime_error e) {
     std::cerr << e.what() << std::endl;
     // return 0;
    }
     if (root) root->show();
    // root->show();
     auto end = std::chrono::high_resolution_clock::now();       // end timer

    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    cout << "\nScanning & Parsing Execution time: " << duration.count() << "ms" << endl;

    // if (root) root->show();
    return 0;
}