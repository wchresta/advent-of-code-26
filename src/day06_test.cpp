#include "day06.h"

#include <absl/status/status_matchers.h>
#include <gtest/gtest.h>

#include <string>

#include "core.h"
#include "gmock/gmock.h"

namespace day06 {
namespace {
using core::IPos;

const std::string kTestInput = R"(7-8
6-9,8
1-4,6
5-7,6,2
9-2,4
3-1
8-3
)";

TEST(Day06Test, Solve1ReturnsCorrectValue) {
  EXPECT_THAT(Solve1(kTestInput), absl_testing::IsOkAndHolds("6"));
}
TEST(Day06Test, Solve2ReturnsCorrectValue) {
  PosMap pos;
  pos[1] = IPos(11, 20);
  pos[2] = IPos(10, 22);
  pos[3] = IPos(12, 20);

  EXPECT_THAT(Solve2(pos, 7, kTestInput), absl_testing::IsOkAndHolds("12,22"));
}
}  // namespace
}  // namespace day06
