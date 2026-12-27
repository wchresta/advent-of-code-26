#include "day07.h"

#include <absl/status/status_matchers.h>
#include <gtest/gtest.h>

#include <string>

#include "gmock/gmock.h"

namespace day07 {
namespace {

const std::string kTestInput = R"(A is at 10606,13707
B is +17,-161 from A
C is -91,+60 from D
E is at 10379,13888
G is +0,-0 from H
SHOVEL is between F and C
F is at 9960,13817
D is between E and B
)";

TEST(Day07Test, Solve1ReturnsCorrectValue) {
  EXPECT_THAT(Solve(kTestInput), absl_testing::IsOkAndHolds("10185,13797\n0,0"));
}
}  // namespace
}  // namespace day07
