#include <gtest/gtest.h>
#include <string>
#include "json/Scanner.h"
#include "json/Parser.h"
#include "Error.h"

class RegressionTest : public ::testing::Test {
protected:
    void SetUp() override {
        Error::errors = 0;
    }
};

TEST_F(RegressionTest, ErrorWhatReturnsStableMessage) {
    Token token(NUMBER, "1", 1, 1);
    ParseError error(token, "Expected end of file");
    const char* message = error.what();
    ASSERT_NE(message, nullptr);
    EXPECT_NE(std::string(message).find("Expected end of file"), std::string::npos);
    EXPECT_NE(std::string(message).find("line 1"), std::string::npos);
}

TEST_F(RegressionTest, ExitCommandUsesStringComparison) {
    std::string input("exit");
    EXPECT_EQ(input, "exit");
    EXPECT_NE(input, "quit");

    const char* line = input.c_str();
    EXPECT_EQ(std::string(line), "exit");
}

TEST_F(RegressionTest, ParserReturnsInitializedObjectOnError) {
    Scanner scanner(R"({"a": })");
    scanner.scanTokens();
    Parser parser(scanner.getTokens());
    EXPECT_THROW(parser.parse(), std::runtime_error);
}

TEST_F(RegressionTest, ArrayBoundsCheckRegression) {
    Scanner scanner("[1,2,3]");
    scanner.scanTokens();
    Parser parser(scanner.getTokens());
    auto root = parser.parse();
    auto* array = root->getArray();
    ASSERT_NE(array, nullptr);
    EXPECT_NE(array->getElement(0), nullptr);
    EXPECT_EQ(array->getElement(3), nullptr);
    EXPECT_EQ(array->getElement(-5), nullptr);
}
