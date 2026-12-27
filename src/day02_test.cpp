#include "day02.h"

#include <absl/status/status_matchers.h>
#include <gtest/gtest.h>

#include "gmock/gmock.h"

namespace day02 {
namespace {
using absl_testing::IsOkAndHolds;
TEST(Day02Test, Solve1ReturnsCorrectValue) {
  EXPECT_THAT(day02::Solve1("obbvb"), IsOkAndHolds("16"));
  EXPECT_THAT(day02::Solve1("roygbv"), IsOkAndHolds("11"));
  EXPECT_THAT(day02::Solve1("vbgyor"), IsOkAndHolds("30"));
  EXPECT_THAT(day02::Solve1("vvvvvv"), IsOkAndHolds("35"));
}
TEST(Day02Test, Solve2ReturnsCorrectValue) {
  EXPECT_THAT(day02::Solve2("rybryb"), IsOkAndHolds("32"));
  EXPECT_THAT(day02::Solve2("vrvbvg"), IsOkAndHolds("33"));
  EXPECT_THAT(day02::Solve2("groovyyoyo"), IsOkAndHolds("55"));
  EXPECT_THAT(day02::Solve2("roygbvroygbvroygbv"), IsOkAndHolds("103"));
}
}  // namespace
}  // namespace day02