#ifndef JSON_PARSER_STRUCTURE_TREE_H
#define JSON_PARSER_STRUCTURE_TREE_H

#include "../json/AstNodes.h"
#include <iosfwd>
#include <string>

class StructureTree {
public:
    static void print(AstNode* root, std::ostream& os, int maxDepth = -1, bool useColor = true);
};

#endif //JSON_PARSER_STRUCTURE_TREE_H
