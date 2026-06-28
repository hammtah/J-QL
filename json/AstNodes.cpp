#include "AstNodes.h"
#include <algorithm>
#include <iomanip>

namespace {
    void writeIndent(std::ostream& os, int indent) {
        for (int i = 0; i < indent; i++) {
            os << "  ";
        }
    }

    void writeEscaped(std::ostream& os, const std::string& s) {
        os << '"';
        for (unsigned char c : s) {
            switch (c) {
                case '"':
                    os << "\\\"";
                    break;
                case '\\':
                    os << "\\\\";
                    break;
                case '\b':
                    os << "\\b";
                    break;
                case '\f':
                    os << "\\f";
                    break;
                case '\n':
                    os << "\\n";
                    break;
                case '\r':
                    os << "\\r";
                    break;
                case '\t':
                    os << "\\t";
                    break;
                default:
                    if (c < 0x20) {
                        os << "\\u"
                           << std::hex << std::uppercase << std::setw(4) << std::setfill('0')
                           << static_cast<unsigned int>(c)
                           << std::dec << std::nouppercase;
                    } else {
                        os << c;
                    }
                    break;
            }
        }
        os << '"';
    }

    void writeTerminalValue(std::ostream& os, const Token& token) {
        switch (token.getType()) {
            case STRING:
                writeEscaped(os, token.getLexeme());
                break;
            case NUMBER:
                os << token.getLexeme();
                break;
            case TRUE:
                os << "true";
                break;
            case FALSE:
                os << "false";
                break;
            case NIL:
                os << "null";
                break;
            default:
                os << token.getLexeme();
                break;
        }
    }
}

void AstNode::show(int indent) const {
    toJson(std::cout, indent);
    std::cout << '\n';
}

void AstNode::printIndent(int indent) {
    writeIndent(std::cout, indent);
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

void ValueNode::toJson(std::ostream& os, int indent) const {
    switch (k) {
        case TERMINAL:
            writeTerminalValue(os, value);
            break;
        case OBJECT:
            object->toJson(os, indent);
            break;
        case ARRAY:
            array->toJson(os, indent);
            break;
        default:
            break;
    }
}

void ValueNode::show(int indent) const {
    toJson(std::cout, indent);
    std::cout << '\n';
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

void ObjectNode::toJson(std::ostream& os, int indent) const {
    os << "{\n";
    bool first = true;
    for (const auto& [k, v] : members) {
        if (!first) {
            os << ",\n";
        }
        first = false;
        writeIndent(os, indent + 1);
        writeEscaped(os, k);
        os << ": ";
        v->toJson(os, indent + 1);
    }
    if (!members.empty()) {
        os << '\n';
    }
    writeIndent(os, indent);
    os << '}';
}

void ObjectNode::show(int indent) const {
    toJson(std::cout, indent);
    std::cout << '\n';
}

int ObjectNode::getKind() {
    return OBJECT;
}

std::vector<SuggestionDTO> ObjectNode::getSuggestions() const {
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

std::vector<SuggestionDTO> ObjectNode::getStringKeySuggestions() const {
    std::vector<SuggestionDTO> suggs;
    for (const auto& [k, v] : members) {
        SuggestionDTO dto;
        dto.suggestion = "[\"" + k + "\"]";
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

std::vector<SuggestionDTO> ArrayNode::getIndexSuggestions(int maxCount) const {
    std::vector<SuggestionDTO> suggs;
    const int count = static_cast<int>(std::min(elements.size(), static_cast<size_t>(maxCount)));
    for (int i = 0; i < count; i++) {
        SuggestionDTO dto;
        dto.suggestion = "[" + std::to_string(i) + "]";
        dto.type = static_cast<AstNode::Kind>(elements[static_cast<size_t>(i)]->getKind());
        dto.numberOfElements = 0;
        suggs.push_back(dto);
    }
    return suggs;
}

void ArrayNode::toJson(std::ostream& os, int indent) const {
    os << "[\n";
    bool first = true;
    for (const auto& element : elements) {
        if (!first) {
            os << ",\n";
        }
        first = false;
        writeIndent(os, indent + 1);
        element->toJson(os, indent + 1);
    }
    if (!elements.empty()) {
        os << '\n';
    }
    writeIndent(os, indent);
    os << ']';
}

void ArrayNode::show(int indent) const {
    toJson(std::cout, indent);
    std::cout << '\n';
}

int ArrayNode::getKind() {
    return ARRAY;
}
