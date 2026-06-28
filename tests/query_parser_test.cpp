#include <gtest/gtest.h>
#include "Query/QueryScanner.h"
#include "Query/QueryParser.h"
#include "Error.h"

class QueryParserTest : public ::testing::Test {
protected:
    void SetUp() override {
        Error::errors = 0;
    }
};

TEST_F(QueryParserTest, RejectsOversizedArrayIndex) {
    QueryScanner scanner("players[999999999999999999999]");
    scanner.scanTokens();
    QueryParser parser(scanner.getTokens());
    EXPECT_THROW(parser.parse(), QueryError);
}
