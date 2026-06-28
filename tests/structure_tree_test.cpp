#include <gtest/gtest.h>
#include <sstream>
#include "json/Scanner.h"
#include "json/Parser.h"
#include "cmd/StructureTree.h"

class StructureTreeTest : public ::testing::Test {
protected:
    std::unique_ptr<AstNode> parse(const std::string& source) {
        Scanner scanner(source);
        scanner.scanTokens();
        Parser parser(scanner.getTokens());
        return parser.parse();
    }

    static std::string stripAnsi(std::string text) {
        std::string result;
        result.reserve(text.size());
        for (size_t i = 0; i < text.size();) {
            if (text[i] == '\033' && i + 1 < text.size() && text[i + 1] == '[') {
                i += 2;
                while (i < text.size() && text[i] != 'm') {
                    ++i;
                }
                if (i < text.size()) {
                    ++i;
                }
                continue;
            }
            result.push_back(text[i++]);
        }
        return result;
    }
};

TEST_F(StructureTreeTest, PrintsObjectTreeWithCounts) {
    auto root = parse(R"({"players": [{"name": "Steve"}], "meta": {"version": "1.0"}})");
    std::ostringstream out;
    StructureTree::print(root.get(), out, -1, false);
    const std::string text = out.str();
    EXPECT_NE(text.find("root{2}"), std::string::npos);
    EXPECT_NE(text.find("players[1]"), std::string::npos);
    EXPECT_NE(text.find("[0]{1}"), std::string::npos);
    EXPECT_NE(text.find("name  \"Steve\""), std::string::npos);
    EXPECT_NE(text.find("meta{1}"), std::string::npos);
}

TEST_F(StructureTreeTest, RespectsDepthLimit) {
    auto root = parse(R"({"a": {"b": {"c": 1}}})");
    std::ostringstream out;
    StructureTree::print(root.get(), out, 2, false);
    const std::string text = out.str();
    EXPECT_NE(text.find("a{1}"), std::string::npos);
    EXPECT_NE(text.find("b{1}"), std::string::npos);
    EXPECT_NE(text.find("..."), std::string::npos);
    EXPECT_EQ(text.find("c"), std::string::npos);
}

TEST_F(StructureTreeTest, UsesTreePrefixes) {
    auto root = parse(R"({"a": 1, "b": 2})");
    std::ostringstream out;
    StructureTree::print(root.get(), out, -1, false);
    const std::string text = out.str();
    EXPECT_NE(text.find("├── a"), std::string::npos);
    EXPECT_NE(text.find("└── b"), std::string::npos);
}

TEST_F(StructureTreeTest, ColoredOutputContainsAnsiCodes) {
    auto root = parse(R"({"items": [1, 2]})");
    std::ostringstream out;
    StructureTree::print(root.get(), out, -1, true);
    EXPECT_NE(out.str().find("\033[34m"), std::string::npos);
    EXPECT_NE(out.str().find("\033[32m"), std::string::npos);
    const std::string plain = stripAnsi(out.str());
    EXPECT_NE(plain.find("items[2]"), std::string::npos);
}
