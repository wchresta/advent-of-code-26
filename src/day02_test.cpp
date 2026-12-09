#include "day02.h"

#include <absl/status/status_matchers.h>
#include <gtest/gtest.h>

namespace day02 {
namespace {
TEST(Day02Test, Solve1ReturnsCorrectValue) {
  EXPECT_THAT(day02::solve1("obbvb"), absl_testing::IsOkAndHolds("16"));
  EXPECT_THAT(day02::solve1("roygbv"), absl_testing::IsOkAndHolds("11"));
  EXPECT_THAT(day02::solve1("vbgyor"), absl_testing::IsOkAndHolds("30"));
  EXPECT_THAT(day02::solve1("vvvvvv"), absl_testing::IsOkAndHolds("35"));
}
TEST(Day02Test, Solve2ReturnsCorrectValue) {
  EXPECT_THAT(day02::solve2("rybryb"), absl_testing::IsOkAndHolds("32"));
  EXPECT_THAT(day02::solve2("vrvbvg"), absl_testing::IsOkAndHolds("33"));
  EXPECT_THAT(day02::solve2("groovyyoyo"), absl_testing::IsOkAndHolds("55"));
  EXPECT_THAT(day02::solve2("roygbvroygbvroygbv"), absl_testing::IsOkAndHolds("103"));
}
}  // namespace
}  // namespace day02