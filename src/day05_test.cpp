#include "day05.h"

#include <absl/status/status_matchers.h>
#include <gtest/gtest.h>

#include <string>

#include "gmock/gmock.h"

namespace day05 {
namespace {

const std::string kTestInput = "[9] [*9] [/2] [1->9] [oct] [bksp]";

TEST(Day05Test, Solve1ReturnsCorrectValue) {
  EXPECT_THAT(Solve1(kTestInput), absl_testing::IsOkAndHolds("4268"));
}
TEST(Day05Test, Solve2ReturnsCorrectValue) {
  EXPECT_THAT(Solve2(kTestInput), absl_testing::IsOkAndHolds("35332647"));
}
}  // namespace
}  // namespace day05
