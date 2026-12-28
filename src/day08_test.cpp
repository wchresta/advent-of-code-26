#include "day08.h"

#include <absl/status/status_matchers.h>
#include <gtest/gtest.h>

#include <string>

#include "gmock/gmock.h"

namespace day08 {
namespace {

const std::string kTestInput = R"(Seed: abcde
Password start: 60
Password length: 8
)";

TEST(Day08Test, Solve1ReturnsCorrectValue) {
  EXPECT_THAT(Solve1(kTestInput), absl_testing::IsOkAndHolds("dceacbed"));
}
TEST(Day08Test, Part1FullString) {
  EXPECT_THAT(PWParams("abcde", 1, 71).LookupFull(),
              "abcdeacbedccaedebcaecdebcaaccdebcdeaccdebbedeaccdeacbedeaccdceacbedeacc");
}
TEST(Day08Test, Solve2ReturnsCorrectValue) {
  EXPECT_THAT(Solve2(kTestInput), absl_testing::IsOkAndHolds("edebcaac"));
}
}  // namespace
}  // namespace day08
