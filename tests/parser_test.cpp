#include <gtest/gtest.h>
#include "json/Scanner.h"
#include "json/Parser.h"
#include "Error.h"

class ParserTest : public ::testing::Test {
protected:
    void SetUp() override {
        Error::errors = 0;
    }

    std::unique_ptr<AstNode> parse(const std::string& source) {
        Scanner scanner(source);
        scanner.scanTokens();
        Parser parser(scanner.getTokens());
        return parser.parse();
    }
};

TEST_F(ParserTest, ParsesObject) {
    auto root = parse(R"({"name": "Ali", "age": 13})");
    ASSERT_NE(root, nullptr);
    EXPECT_EQ(root->getKind(), AstNode::OBJECT);
    auto* object = root->getObject();
    ASSERT_NE(object, nullptr);
    EXPECT_NE(object->getMember("name"), nullptr);
    EXPECT_NE(object->getMember("age"), nullptr);
}

TEST_F(ParserTest, ParsesArray) {
    auto root = parse("[1, 2, 3]");
    ASSERT_NE(root, nullptr);
    EXPECT_EQ(root->getKind(), AstNode::ARRAY);
    auto* array = root->getArray();
    ASSERT_NE(array, nullptr);
    EXPECT_EQ(array->getElements().size(), 3u);
}

TEST_F(ParserTest, ParsesNestedStructure) {
    auto root = parse(R"({"users": [{"id": 1}]})");
    ASSERT_NE(root, nullptr);
    auto* users = root->getObject()->getMember("users");
    ASSERT_NE(users, nullptr);
    EXPECT_EQ(users->getKind(), AstNode::ARRAY);
    EXPECT_NE(users->getArray()->getElement(0), nullptr);
}

TEST_F(ParserTest, ParsesEmptyObjectAndArray) {
    auto objectRoot = parse("{}");
    ASSERT_NE(objectRoot, nullptr);
    EXPECT_EQ(objectRoot->getObject()->getMembers().size(), 0u);

    auto arrayRoot = parse("[]");
    ASSERT_NE(arrayRoot, nullptr);
    EXPECT_EQ(arrayRoot->getArray()->getElements().size(), 0u);
}

TEST_F(ParserTest, RejectsMultipleRoots) {
    EXPECT_THROW(parse(R"({"a":1}{"b":2})"), std::runtime_error);
    EXPECT_GT(Error::errors, 0);
}
