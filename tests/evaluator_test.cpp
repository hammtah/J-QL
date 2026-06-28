#include <gtest/gtest.h>
#include "json/Scanner.h"
#include "json/Parser.h"
#include "Query/QueryParser.h"
#include "Query/QueryScanner.h"
#include "Query/QueryNodes.h"
#include "Error.h"

class EvaluatorTest : public ::testing::Test {
protected:
    void SetUp() override {
        Error::errors = 0;
    }

    std::unique_ptr<AstNode> loadJson(const std::string& source) {
        Scanner scanner(source);
        scanner.scanTokens();
        Parser parser(scanner.getTokens());
        return parser.parse();
    }

    Query parseQuery(const std::string& queryText) {
        QueryScanner scanner(queryText);
        scanner.scanTokens();
        QueryParser parser(scanner.getTokens());
        return parser.parse();
    }
};

TEST_F(EvaluatorTest, FieldStepSelectsMember) {
    auto root = loadJson(R"({"name": "Ali", "age": 13})");
    Query query;
    query.insert(std::make_unique<FieldStep>("name"));

    NodeSet result = query.apply({root.get()});
    ASSERT_EQ(result.size(), 1u);
    ASSERT_NE(result[0], nullptr);
    EXPECT_EQ(result[0]->getKind(), AstNode::TERMINAL);
}

TEST_F(EvaluatorTest, ArrayIndexStepSelectsElement) {
    auto root = loadJson(R"([{"id": 1}, {"id": 2}])");
    Query query;
    query.insert(std::make_unique<ArrayIndexStep>(1));
    query.insert(std::make_unique<FieldStep>("id"));

    NodeSet result = query.apply({root.get()});
    ASSERT_EQ(result.size(), 1u);
    ASSERT_NE(result[0], nullptr);
    EXPECT_EQ(result[0]->getKind(), AstNode::TERMINAL);
}

TEST_F(EvaluatorTest, ArrayIndexOutOfRangeReturnsNull) {
    auto root = loadJson("[1, 2, 3]");
    auto* array = root->getArray();
    EXPECT_EQ(array->getElement(99), nullptr);
    EXPECT_EQ(array->getElement(-1), nullptr);
}

TEST_F(EvaluatorTest, ArrayAllStepExpandsElements) {
    auto root = loadJson(R"([{"id": 1}, {"id": 2}])");
    Query query;
    query.insert(std::make_unique<ArrayAllStep>());

    NodeSet result = query.apply({root.get()});
    EXPECT_EQ(result.size(), 2u);
}

TEST_F(EvaluatorTest, ObjectIndexStepUsesStringKey) {
    auto root = loadJson(R"({"meta": {"version": "1.0"}})");
    Query query;
    query.insert(std::make_unique<ObjectIndexStep>("meta"));
    query.insert(std::make_unique<FieldStep>("version"));

    NodeSet result = query.apply({root.get()});
    ASSERT_EQ(result.size(), 1u);
    ASSERT_NE(result[0], nullptr);
    EXPECT_EQ(result[0]->getKind(), AstNode::TERMINAL);
}

TEST_F(EvaluatorTest, ApplyLastValidStopsAtInvalidField) {
    auto root = loadJson(R"({"users": [{"name": "Ali"}]})");
    Query query = parseQuery("users[0].nam");

    NodeSet full = query.apply({root.get()});
    ASSERT_EQ(full.size(), 1u);
    EXPECT_EQ(full[0], nullptr);

    NodeSet partial = query.applyLastValid({root.get()});
    ASSERT_EQ(partial.size(), 1u);
    ASSERT_NE(partial[0], nullptr);
    EXPECT_EQ(partial[0]->getKind(), AstNode::OBJECT);
}

TEST_F(EvaluatorTest, QueryParserConsumesClosingBracket) {
    Query query = parseQuery("[0]");
    auto root = loadJson("[10, 20]");
    NodeSet result = query.apply({root.get()});
    ASSERT_EQ(result.size(), 1u);
    ASSERT_NE(result[0], nullptr);
    EXPECT_EQ(result[0]->getKind(), AstNode::TERMINAL);
}
