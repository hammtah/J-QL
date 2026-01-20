//
// Created by taha on 1/15/26.
//

#ifndef JSON_PARSER_SUGGESTIONDTO_H
#define JSON_PARSER_SUGGESTIONDTO_H
#include <replxx.hxx>
#include <string>
// #include "../AstNodes.h"

// enum Kind{OBJECT, ARRAY, TERMINAL, NOTHING};

class SuggestionDTO {
public:
    // virtual ~SuggestionDTO() = default;
    //  SuggestionDTO(){};
    std::string suggestion;
    int type; // enum Kind{OBJECT, ARRAY, TERMINAL, NOTHING};
    int numberOfElements;
    replxx::Replxx::Color color;
    std::string toString() {
        std::string typeStr = "";
        std::string typeStrEnd = "";
        std::string numberOfElementsString = std::to_string(numberOfElements);
        switch (type) {
            case 0://object
                typeStr = "{";
                typeStrEnd = "}";
                color = replxx::Replxx::Color::BLUE;
                break;
            case 1://array
                typeStr = "[";
                typeStrEnd = "]";
                color = replxx::Replxx::Color::GREEN;
                break;
            default:
                // typeStr = "";
                // typeStrEnd = "";
                numberOfElementsString = "";
                color = replxx::Replxx::Color::DEFAULT;
                break;
        }
        return suggestion + typeStr + numberOfElementsString + typeStrEnd;
    }
};
#endif //JSON_PARSER_SUGGESTIONDTO_H