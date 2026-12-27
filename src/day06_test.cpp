#include "day06.h"

#include <absl/status/status_matchers.h>
#include <gtest/gtest.h>

#include <string>

#include "gmock/gmock.h"

namespace day06 {
namespace {

const std::string k_test_input = R"(7-8
6-9,8
1-4,6
5-7,6,2
9-2,4
3-1
8-3
)";

TEST(Day06Test, Solve1ReturnsCorrectValue) {
  EXPECT_THAT(Solve1(k_test_input), absl_testing::IsOkAndHolds("6"));
}
TEST(Day06Test, Solve2ReturnsCorrectValue) {
  PosMap pos;
  pos[1] = Pos(11, 20);
  pos[2] = Pos(10, 22);
  pos[3] = Pos(12, 20);

  EXPECT_THAT(Solve2(pos, 7, k_test_input), absl_testing::IsOkAndHolds("12,22"));
}
}  // namespace
}  // namespace day06
