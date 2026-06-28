#include <gtest/gtest.h>
#include <sstream>
#include "json/Scanner.h"
#include "json/Parser.h"

class SerializerTest : public ::testing::Test {
protected:
    std::unique_ptr<AstNode> parse(const std::string& source) {
        Scanner scanner(source);
        scanner.scanTokens();
        Parser parser(scanner.getTokens());
        return parser.parse();
    }
};

TEST_F(SerializerTest, EmitsValidJsonShape) {
    auto root = parse(R"({"name": "Ali", "scores": [1, 2, 3]})");
    std::ostringstream out;
    root->toJson(out);
    const std::string json = out.str();
    EXPECT_NE(json.find("\"name\": \"Ali\""), std::string::npos);
    EXPECT_NE(json.find("\"scores\": ["), std::string::npos);
    EXPECT_NE(json.find("1,"), std::string::npos);
    EXPECT_NE(json.find("3"), std::string::npos);
}

TEST_F(SerializerTest, NestedObjectUsesInlineBraces) {
    auto root = parse(R"({"meta": {"version": "1.0"}})");
    std::ostringstream out;
    root->toJson(out);
    const std::string json = out.str();
    EXPECT_NE(json.find("\"meta\": {"), std::string::npos);
    EXPECT_NE(json.find("\"version\": \"1.0\""), std::string::npos);
}

TEST_F(SerializerTest, ReEscapesSpecialCharacters) {
    auto root = parse(R"({"text": "a\"b\\c\nd"})");
    std::ostringstream out;
    root->toJson(out);
    const std::string json = out.str();
    EXPECT_NE(json.find(R"("text": "a\"b\\c\nd")"), std::string::npos);

    Scanner scanner(json);
    scanner.scanTokens();
    Parser parser(scanner.getTokens());
    EXPECT_NO_THROW(parser.parse());
}
