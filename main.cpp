#include <iostream>
// #include "json/AstNodes.h"
// #include "json/AstNodes.cpp"
#include "json/Parser.h"
// #include "json/Parser.cpp"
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

using namespace std;
// void test(std::string input, NodeSet* ev, std::vector<QueryToken> tokens) ;
vector<SuggestionDTO>  suggest(std::string input, AstNode* root);
int startPos;
int main(int argc, char** argv) {
    replxx::Replxx rx;
    rx.set_word_break_characters(" .[]\"");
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



    rx.set_completion_callback(
            // [root](std::string const& context, int& ctxLen) -> replxx::Replxx::completions_t {
            [root](std::string const& context, int& ctxLen) -> replxx::Replxx::completions_t {
            replxx::Replxx::completions_t completions;
            auto suggs = suggest(context, root);
            for (auto s : suggs) {
                completions.emplace_back(s.toString(), s.color);
            }
            return completions;

        }
    );

    while (true) {
        char const* line = rx.input("json> ");
        if (!line) break;

        QueryScanner qs(line);
        qs.scanTokens();
        // vector<vector<QueryToken>> tt = qs.getTokens();
        // for (auto tokens:tt) {
        auto tokens = qs.getTokens();
        QueryParser qp(tokens);
        auto query = qp.parse();
        QueryEvaluator qe;
        qe.evaluate(query, root);

        // string input(line);
        // if (!input.empty()) {
        rx.history_add(line);
        // }

    }
    return 0;
}

//Check if a string is a number
bool is_digits(const std::string &str) {
    return std::all_of(str.begin(), str.end(), [](unsigned char c) {
        return ::isdigit(c);
    });
}

//get suggestions based on the uncompleted word and the type of it's parent(object, array..)
vector<SuggestionDTO> getSuggestions(std::string input, NodeSet* result, std::vector<QueryToken> tokens) {
    vector<SuggestionDTO> suggestions;
    //Get last element -1 because the last token is always EOF
    auto beforeLast = tokens.at(tokens.size()-2);//uncompleted word
    auto beforeBeforeLast = tokens.at(tokens.size()-3);//delimiter

    startPos = beforeBeforeLast.getColumn();

    if (beforeBeforeLast.getLexeme() == "." || beforeBeforeLast.getLexeme() == "[\"") {
        // std::vector<std::string> fields;
        std::vector<SuggestionDTO> fields;
        //Get all fields
        for (auto r: *result) {
            // auto keys = r->getObject()->getMembersKeys();
            auto suggestionsDTO = r->getObject()->getSuggestions();
            // std::vector<std::string> keys;
            // for (auto dto: suggestionsDTO) {
            //     keys.push_back(dto.suggestion);
            // }
            // fields.insert(fields.end(), keys.begin(), keys.end());
            fields.insert(fields.end(), suggestionsDTO.begin(), suggestionsDTO.end());
            //new suggestion(key, kind, numberOfElements);
        }
        //Get matching field
        for (auto f: fields) {
            if (f.suggestion.starts_with(beforeLast.getLexeme())) {
                //TODO: CHECK FOR DUPLICATES
                suggestions.push_back(f);
            }
        }
    }
    // else if (beforeBeforeLast.getLexeme() == "[") {
    // }
    // else if (is_digits(beforeLast.getLexeme())) {
        // suggestions.push_back("]");
    // }else if (beforeLast.getLexeme() == "\"") {
    //     suggestions.push_back("]");
    // }
    //get suggestions for a normal word (without delimiters) so there are no string matching
    else {
        std::vector<SuggestionDTO> fields;
        //Get all fields
        for (auto r: *result) {
            if (r->getObject() != nullptr) {
                // auto keys = r->getObject()->getMembersKeys();
                // fields.insert(fields.end(), keys.begin(), keys.end());
                auto suggestionsDTO = r->getObject()->getSuggestions();
                fields.insert(fields.end(), suggestionsDTO.begin(), suggestionsDTO.end());
            }
        }
        suggestions = fields;
    }
    return suggestions;
}

//parse the query and get suggestions
vector<SuggestionDTO> suggest(std::string input, AstNode* root) {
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
    // for (auto s:suggestions) {
    //     std::cout << s << std::endl;
    // }
    return suggestions;
}
