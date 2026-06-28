#include <gtest/gtest.h>
#include "json/Scanner.h"
#include "Error.h"

class ScannerTest : public ::testing::Test {
protected:
    void SetUp() override {
        Error::errors = 0;
    }
};

TEST_F(ScannerTest, StructuralTokens) {
    Scanner scanner(R"({"a": [1, true, null]})");
    scanner.scanTokens();
    const auto& tokens = scanner.getTokens();
    ASSERT_FALSE(tokens.empty());
    EXPECT_EQ(tokens.back().getType(), EOS);
    EXPECT_EQ(tokens[0].getType(), LEFT_BRACE);
    EXPECT_EQ(tokens[1].getType(), STRING);
    EXPECT_EQ(tokens[2].getType(), COLON);
    EXPECT_EQ(tokens[3].getType(), LEFT_BRACKET);
}

TEST_F(ScannerTest, Numbers) {
    Scanner scanner("-12.5e3");
    scanner.scanTokens();
    const auto& tokens = scanner.getTokens();
    ASSERT_GE(tokens.size(), 2u);
    EXPECT_EQ(tokens[0].getType(), NUMBER);
    EXPECT_EQ(tokens[0].getLexeme(), "-12.5e3");
}

TEST_F(ScannerTest, Keywords) {
    Scanner scanner("true false null");
    scanner.scanTokens();
    const auto& tokens = scanner.getTokens();
    ASSERT_GE(tokens.size(), 4u);
    EXPECT_EQ(tokens[0].getType(), TRUE);
    EXPECT_EQ(tokens[1].getType(), FALSE);
    EXPECT_EQ(tokens[2].getType(), NIL);
}

TEST_F(ScannerTest, StringToken) {
    Scanner scanner(R"("hello")");
    scanner.scanTokens();
    const auto& tokens = scanner.getTokens();
    ASSERT_GE(tokens.size(), 2u);
    EXPECT_EQ(tokens[0].getType(), STRING);
    EXPECT_EQ(tokens[0].getLexeme(), "hello");
}

TEST_F(ScannerTest, TracksLineAndColumn) {
    Scanner scanner("{\n  \"a\": 1\n}");
    scanner.scanTokens();
    const auto& tokens = scanner.getTokens();
    ASSERT_GE(tokens.size(), 2u);
    EXPECT_EQ(tokens[0].getLine(), 1);
    EXPECT_GT(tokens[1].getLine(), 1);
}

TEST_F(ScannerTest, LexicalErrorIncrementsCounter) {
    Scanner scanner("{bad}");
    scanner.scanTokens();
    EXPECT_GT(Error::errors, 0);
}
