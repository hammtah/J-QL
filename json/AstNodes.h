#ifndef JSON_PARSER_ASTNODES_H
#define JSON_PARSER_ASTNODES_H

#include "../cmd/SuggestionDTO.h"
#include "Token.h"
#include <memory>
#include <ostream>
#include <vector>
#include <unordered_map>
#include <iostream>

class ObjectNode;
class ArrayNode;

class AstNode {
public:
    enum Kind { OBJECT, ARRAY, TERMINAL, NOTHING };
    virtual ~AstNode() = default;
    virtual void toJson(std::ostream& os, int indent = 0) const = 0;
    virtual void show(int indent = 0) const;
    static void printIndent(int indent);
    virtual AstNode* getElement(int index);
    virtual AstNode* getMember(std::string key);
    virtual ObjectNode* getObject();
    virtual ArrayNode* getArray();
    virtual int getKind();
};

class ValueNode : public AstNode {
    Token value;
    std::unique_ptr<ObjectNode> object;
    std::unique_ptr<ArrayNode> array;
    Kind k;
public:
    ValueNode();
    AstNode* getMember(std::string key) override;
    ObjectNode* getObject() override;
    ArrayNode* getArray() override;
    void setObjectNode(std::unique_ptr<ObjectNode> _o);
    void setArrayNode(std::unique_ptr<ArrayNode> _a);
    void setToken(const Token& _t);
    int getKind() override;
    void toJson(std::ostream& os, int indent = 0) const override;
    void show(int indent = 0) const override;
    const Token& getToken() const { return value; }
};

class ObjectNode : public AstNode {
    std::unordered_map<std::string, std::unique_ptr<ValueNode>> members;
public:
    explicit ObjectNode(std::unordered_map<std::string, std::unique_ptr<ValueNode>> _members);
    AstNode* getMember(std::string key) override;
    std::vector<std::string> getMembersKeys();
    std::unordered_map<std::string, ValueNode*> getMembers();
    int getKind() override;
    std::vector<SuggestionDTO> getSuggestions() const;
    std::vector<SuggestionDTO> getStringKeySuggestions() const;
    void toJson(std::ostream& os, int indent = 0) const override;
    void show(int indent = 0) const override;
};

class ArrayNode : public AstNode {
    std::vector<std::unique_ptr<ValueNode>> elements;
public:
    explicit ArrayNode(std::vector<std::unique_ptr<ValueNode>> _elements);
    AstNode* getElement(int index) override;
    std::vector<ValueNode*> getElements();
    std::vector<SuggestionDTO> getIndexSuggestions(int maxCount = 20) const;
    void toJson(std::ostream& os, int indent = 0) const override;
    void show(int indent) const override;
    int getKind() override;
};

using NodeSet = std::vector<AstNode*>;

#endif //JSON_PARSER_ASTNODES_H
