#include <gtest/gtest.h>
#include <gmock/gmock-matchers.h>

using namespace testing;

TEST(ServerTestCase1, TestServer)
{
    EXPECT_EQ(1, 1);
    ASSERT_THAT(0, Eq(0));
}
