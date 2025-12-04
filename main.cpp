#include <iostream>

#include "Parser.h"
#include "Reader.h"
#include "Scanner.h"
#include "string"
using namespace std;
int main() {
    Reader r("/home/taha/CLionProjects/json-parser/data.json");
    r.readFile();
    string s = r.getText();
    // std::cout << s;

    //helper array
    vector<string> tokens = {"COMMA", "COLON", "LEFTBRACE", "RIGHTBRACE", "LEFTBRACKET", "RIGHTBRACKET", "NUMBER", "STRING", "TRUE", "FALSE", "NIL", "EOS"};

    Scanner scanner(r.getText());
    scanner.scanTokens();
    // for (auto& token: scanner.getTokens()) {
    //     std::cout << "Token: " << token.getLexeme() << " ("<< tokens[token.getType()] <<")"<< std::endl;
    // }
    Parser parser(scanner.getTokens());
    auto root = parser.parse();
    root->show();
    return 0;
}