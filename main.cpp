#include <iostream>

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
        auto end = std::chrono::high_resolution_clock::now();       // end timer
        root = parser.parse();
        ValueNode* b = dynamic_cast<ValueNode *>(root);
        root->get("user")->get("id")->show();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
        cout << "\nScanning & Parsing Execution time: " << duration.count() << "ms" << endl;
        // if (root) root->show();
        // auto* vroot = dynamic_cast<ObjectNode *>(root);
        // auto* vroot = root->getValue();
        // auto* objRoot = dynamic_cast<ObjectNode*>(vroot);
        // std::cout << objRoot->getNode("user")->getNode("name")->getValue();
        // std::cout << vroot->getNode("user")->getNode("name")->getValue();
        // root->get("user")->get("active")->get("maybe")->show();
        // std::cout << root->getNode("user")->getNode("roles")->get(1)->get(0)->getLexeme();
        // root->get("user")->get("roles")->get(1)->get(0)->show();
        // root->get("user")->get("roles")->show();
        cout << "My notifications: " ;
        root->get("user")->get("settings")->get("notifications")->get("sms")->show();
        // root->get("user")->get("friends")->get(-1)->get("name")->show();
        //user.friends[0,2].name
        // auto a = root->get("user")->get("friends")->get(0,2);
        // for (auto i: a) {
        //     cout << "{\n" ;
        //     cout << "\tname: " ;i->get("name")->show();
        //     cout << "\tage: " ;i->get("age")->show();
        //     cout << "}" << endl;
        //     // i->show();
        // }
        // std::cout << vroot->getNode("user")->getObject()->getNode("roles")->getArray()->get(0)->getValue();
    }catch (std::runtime_error e) {
        std::cerr << e.what() << std::endl;
    }



    // if (root) root->show();
    return 0;
}