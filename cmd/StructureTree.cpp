#include "StructureTree.h"

#include <sstream>
#include <vector>

namespace {
    struct Ansi {
        static constexpr const char* reset = "\033[0m";
        static constexpr const char* blue = "\033[34m";
        static constexpr const char* green = "\033[32m";
        static constexpr const char* dim = "\033[2m";
    };

    std::string formatSuffix(int kind, int count) {
        switch (kind) {
            case AstNode::OBJECT:
                return "{" + std::to_string(count) + "}";
            case AstNode::ARRAY:
                return "[" + std::to_string(count) + "]";
            default:
                return "";
        }
    }

    std::string terminalPreview(ValueNode* node) {
        std::ostringstream oss;
        const Token& token = node->getToken();
        switch (token.getType()) {
            case STRING: {
                const std::string& value = token.getLexeme();
                if (value.size() > 40) {
                    oss << '"' << value.substr(0, 37) << "...\"";
                } else {
                    oss << '"' << value << '"';
                }
                break;
            }
            case NUMBER:
            case TRUE:
            case FALSE:
            case NIL:
                oss << token.getLexeme();
                break;
            default:
                oss << token.getLexeme();
                break;
        }
        return oss.str();
    }

    void writeColored(std::ostream& os, const std::string& text, const char* color, bool useColor) {
        if (useColor && color != nullptr) {
            os << color << text << Ansi::reset;
        } else {
            os << text;
        }
    }

    void printLine(
        std::ostream& os,
        const std::string& prefix,
        const std::string& branch,
        const std::string& label,
        const std::string& suffix,
        const std::string& detail,
        int kind,
        bool useColor) {
        os << prefix << branch;
        const char* color = nullptr;
        if (kind == AstNode::OBJECT) {
            color = Ansi::blue;
        } else if (kind == AstNode::ARRAY) {
            color = Ansi::green;
        }
        writeColored(os, label + suffix, color, useColor);
        if (!detail.empty()) {
            os << (useColor ? Ansi::dim : "");
            os << "  " << detail;
            if (useColor) {
                os << Ansi::reset;
            }
        }
        os << '\n';
    }

    void printValueNode(
        ValueNode* node,
        const std::string& label,
        const std::string& prefix,
        const std::string& branch,
        const std::string& childPrefix,
        int depth,
        int maxDepth,
        bool useColor,
        std::ostream& os);

    void printChildren(
        const std::vector<std::pair<std::string, ValueNode*>>& children,
        const std::string& prefix,
        int depth,
        int maxDepth,
        bool useColor,
        std::ostream& os) {
        if (maxDepth >= 0 && depth >= maxDepth) {
            os << prefix << "└── ...\n";
            return;
        }
        for (size_t i = 0; i < children.size(); ++i) {
            const bool isLast = i + 1 == children.size();
            const std::string branch = isLast ? "└── " : "├── ";
            const std::string childPrefix = prefix + (isLast ? "    " : "│   ");
            printValueNode(children[i].second, children[i].first, prefix, branch, childPrefix, depth, maxDepth, useColor, os);
        }
    }

    void printValueNode(
        ValueNode* node,
        const std::string& label,
        const std::string& prefix,
        const std::string& branch,
        const std::string& childPrefix,
        int depth,
        int maxDepth,
        bool useColor,
        std::ostream& os) {
        if (node == nullptr) {
            printLine(os, prefix, branch, label, "", "null", AstNode::NOTHING, useColor);
            return;
        }

        const int kind = node->getKind();
        if (kind == AstNode::TERMINAL) {
            printLine(os, prefix, branch, label, "", terminalPreview(node), AstNode::TERMINAL, useColor);
            return;
        }

        if (kind == AstNode::OBJECT) {
            auto* object = node->getObject();
            const int count = static_cast<int>(object->getMembers().size());
            printLine(os, prefix, branch, label, formatSuffix(AstNode::OBJECT, count), "", AstNode::OBJECT, useColor);
            std::vector<std::pair<std::string, ValueNode*>> children;
            children.reserve(object->getMembers().size());
            for (const auto& [key, value] : object->getMembers()) {
                children.emplace_back(key, value);
            }
            printChildren(children, childPrefix, depth + 1, maxDepth, useColor, os);
            return;
        }

        if (kind == AstNode::ARRAY) {
            auto* array = node->getArray();
            const auto elements = array->getElements();
            printLine(
                os,
                prefix,
                branch,
                label,
                formatSuffix(AstNode::ARRAY, static_cast<int>(elements.size())),
                "",
                AstNode::ARRAY,
                useColor);
            std::vector<std::pair<std::string, ValueNode*>> children;
            children.reserve(elements.size());
            for (size_t i = 0; i < elements.size(); ++i) {
                children.emplace_back("[" + std::to_string(i) + "]", elements[i]);
            }
            printChildren(children, childPrefix, depth + 1, maxDepth, useColor, os);
        }
    }
}

void StructureTree::print(AstNode* root, std::ostream& os, int maxDepth, bool useColor) {
    if (root == nullptr) {
        os << "(empty)\n";
        return;
    }

    auto* valueNode = dynamic_cast<ValueNode*>(root);
    if (valueNode == nullptr) {
        os << "(unsupported root node)\n";
        return;
    }

    const int kind = valueNode->getKind();
    if (kind == AstNode::OBJECT) {
        auto* object = valueNode->getObject();
        os << (useColor ? Ansi::blue : "");
        os << "root" << formatSuffix(AstNode::OBJECT, static_cast<int>(object->getMembers().size()));
        if (useColor) {
            os << Ansi::reset;
        }
        os << '\n';
        std::vector<std::pair<std::string, ValueNode*>> children;
        for (const auto& [key, value] : object->getMembers()) {
            children.emplace_back(key, value);
        }
        printChildren(children, "", 0, maxDepth, useColor, os);
        return;
    }

    if (kind == AstNode::ARRAY) {
        printValueNode(valueNode, "root", "", "", "", 0, maxDepth, useColor, os);
        return;
    }

    printValueNode(valueNode, "root", "", "", "", 0, maxDepth, useColor, os);
}
