#include <gtest/gtest.h>
#include "json/Scanner.h"
#include "json/Parser.h"
#include "cmd/Autocomplete.h"

class AutocompleteTest : public ::testing::Test {
protected:
    std::unique_ptr<AstNode> loadJson(const std::string& source) {
        Scanner scanner(source);
        scanner.scanTokens();
        Parser parser(scanner.getTokens());
        return parser.parse();
    }
};

TEST_F(AutocompleteTest, SuggestsArrayIndicesAfterOpenBracket) {
    auto root = loadJson(R"({"players": [{"id": 1}, {"id": 2}]})");
    Autocomplete ac;
    auto suggestions = ac.suggest("players[", root.get());
    ASSERT_FALSE(suggestions.empty());
    EXPECT_EQ(suggestions[0].suggestion, "[0]");
}

TEST_F(AutocompleteTest, SuggestsObjectFieldsAfterDot) {
    auto root = loadJson(R"({"players": [{"player": "Steve"}]})");
    Autocomplete ac;
    auto suggestions = ac.suggest("players[0].", root.get());
    ASSERT_FALSE(suggestions.empty());
    bool hasPlayer = false;
    for (const auto& suggestion : suggestions) {
        if (suggestion.suggestion == "player") {
            hasPlayer = true;
            break;
        }
    }
    EXPECT_TRUE(hasPlayer);
}

TEST_F(AutocompleteTest, SuggestsStringKeysInsideBrackets) {
    auto root = loadJson(R"({"meta": {"version": "1.0"}})");
    Autocomplete ac;
    auto suggestions = ac.suggest("meta[\"", root.get());
    ASSERT_FALSE(suggestions.empty());
    bool hasVersion = false;
    for (const auto& suggestion : suggestions) {
        if (suggestion.suggestion == "[\"version\"]") {
            hasVersion = true;
            break;
        }
    }
    EXPECT_TRUE(hasVersion);
}
