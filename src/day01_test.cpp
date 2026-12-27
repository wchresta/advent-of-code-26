#include "day01.h"

#include <absl/status/status_matchers.h>
#include <gtest/gtest.h>

#include <string>

#include "gmock/gmock.h"

namespace day01 {
namespace {
using absl_testing::IsOkAndHolds;

const std::string TEST_INPUT = R"(57
57
55
57
76
78
57
45
43
78
43
76
43
78
57
45
57
76
43
43
76
)";

TEST(Day01Test, SolveReturnsSomething) {
  EXPECT_THAT(day01::solve(TEST_INPUT), IsOkAndHolds("186276\n193050"));
}

}  // namespace
}  // namespace day01
