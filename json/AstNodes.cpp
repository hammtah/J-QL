#include "AstNodes.h"

namespace {
    void printTerminalValue(const Token& token) {
        switch (token.getType()) {
            case STRING:
                std::cout << '"' << token.getLexeme() << '"';
                break;
            case NUMBER:
                std::cout << token.getLexeme();
                break;
            case TRUE:
                std::cout << "true";
                break;
            case FALSE:
                std::cout << "false";
                break;
            case NIL:
                std::cout << "null";
                break;
            default:
                std::cout << token.getLexeme();
                break;
        }
    }
}

void AstNode::printIndent(int indent) {
    for (int i = 0; i < indent; i++) {
        std::cout << "  ";
    }
}

AstNode* AstNode::getElement(int index) { return nullptr; }
AstNode* AstNode::getMember(std::string key) { return nullptr; }
ObjectNode* AstNode::getObject() { return nullptr; }
ArrayNode* AstNode::getArray() { return nullptr; }
int AstNode::getKind() { return NOTHING; }

ValueNode::ValueNode() : k(NOTHING) {}

AstNode* ValueNode::getMember(std::string key) { return nullptr; }

ObjectNode* ValueNode::getObject() {
    return object.get();
}

ArrayNode* ValueNode::getArray() {
    return array.get();
}

void ValueNode::setObjectNode(std::unique_ptr<ObjectNode> _o) {
    k = OBJECT;
    object = std::move(_o);
}

void ValueNode::setArrayNode(std::unique_ptr<ArrayNode> _a) {
    k = ARRAY;
    array = std::move(_a);
}

void ValueNode::setToken(const Token& _t) {
    k = TERMINAL;
    value = _t;
}

int ValueNode::getKind() {
    return k;
}

void ValueNode::show(int indent) const {
    switch (k) {
        case TERMINAL:
            printIndent(indent);
            printTerminalValue(value);
            std::cout << '\n';
            break;
        case OBJECT:
            object->show(indent);
            break;
        case ARRAY:
            array->show(indent);
            break;
        default:
            break;
    }
}

ObjectNode::ObjectNode(std::unordered_map<std::string, std::unique_ptr<ValueNode>> _members)
    : members(std::move(_members)) {}

AstNode* ObjectNode::getMember(std::string key) {
    auto it = members.find(key);
    if (it == members.end()) {
        return nullptr;
    }
    return it->second.get();
}

std::vector<std::string> ObjectNode::getMembersKeys() {
    std::vector<std::string> keys;
    keys.reserve(members.size());
    for (const auto& [k, v] : members) {
        keys.push_back(k);
    }
    return keys;
}

std::unordered_map<std::string, ValueNode*> ObjectNode::getMembers() {
    std::unordered_map<std::string, ValueNode*> result;
    for (auto& [k, v] : members) {
        result[k] = v.get();
    }
    return result;
}

void ObjectNode::show(int indent) const {
    std::cout << "{\n";
    bool first = true;
    for (const auto& [k, v] : members) {
        if (!first) {
            std::cout << ",\n";
        }
        first = false;
        printIndent(indent + 1);
        std::cout << '"' << k << "\": ";
        if (v->getKind() == TERMINAL) {
            printTerminalValue(v->getToken());
        } else {
            std::cout << '\n';
            v->show(indent + 1);
        }
    }
    if (!members.empty()) {
        std::cout << '\n';
    }
    printIndent(indent);
    std::cout << "}\n";
}

int ObjectNode::getKind() {
    return OBJECT;
}

std::vector<SuggestionDTO> ObjectNode::getSuggestions() {
    std::vector<SuggestionDTO> suggs;
    for (const auto& [k, v] : members) {
        SuggestionDTO dto;
        dto.suggestion = k;
        dto.type = static_cast<AstNode::Kind>(v->getKind());
        if (v->getKind() == AstNode::ARRAY) {
            dto.numberOfElements = static_cast<int>(v->getArray()->getElements().size());
        } else if (v->getKind() == AstNode::OBJECT) {
            dto.numberOfElements = static_cast<int>(v->getObject()->getMembers().size());
        }
        suggs.push_back(dto);
    }
    return suggs;
}

ArrayNode::ArrayNode(std::vector<std::unique_ptr<ValueNode>> _elements)
    : elements(std::move(_elements)) {}

AstNode* ArrayNode::getElement(int index) {
    if (index < 0 || static_cast<size_t>(index) >= elements.size()) {
        return nullptr;
    }
    return elements[static_cast<size_t>(index)].get();
}

std::vector<ValueNode*> ArrayNode::getElements() {
    std::vector<ValueNode*> result;
    result.reserve(elements.size());
    for (auto& element : elements) {
        result.push_back(element.get());
    }
    return result;
}

void ArrayNode::show(int indent) const {
    std::cout << "[\n";
    bool first = true;
    for (const auto& element : elements) {
        if (!first) {
            std::cout << ",\n";
        }
        first = false;
        if (element->getKind() == TERMINAL) {
            printIndent(indent + 1);
            printTerminalValue(element->getToken());
        } else {
            element->show(indent + 1);
        }
    }
    if (!elements.empty()) {
        std::cout << '\n';
    }
    printIndent(indent);
    std::cout << "]\n";
}

int ArrayNode::getKind() {
    return ARRAY;
}
