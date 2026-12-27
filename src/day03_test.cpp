#include "day03.h"

#include <absl/status/status_matchers.h>
#include <gtest/gtest.h>

#include <string>
#include <unordered_map>

#include "gmock/gmock.h"

namespace day03 {
namespace {
using absl_testing::IsOkAndHolds;
using std::string;

const std::unordered_map<string, string> kTestCases1 = {
    {R"(
#...#
.....
.....
.....
#...#)",
     "1"},
    {R"(
.#..#
.....
.....
.#..#
.....)",
     "1"},
    {R"(
.....
.....
.##..
.##..
.....)",
     "1"},
    {R"(
#.###
.##.#
##.##
.#.#.
.##.#)",
     "1"},
    {R"(
#..#
.##.
.##.
#..#)",
     "2"},
    {R"(
#...#
.....
..#.#
.....
#.#.#)",
     "2"},
    {R"(
#...#..
.......
..#...#
.......
#...#..
.......
..#...#)",
     "2"},
    {R"(
.##..
.##.#
.....
#.##.
..##.
)",
     "2"},
    {R"(
#.#.#
.....
#.#.#
.....
#.#.#
)",
     "5"},
    {R"(
#####
#####
#####
#####
#####
)",
     "30"},
};

TEST(Day03Test, Solve1ReturnsCorrectValue) {
  for (auto tc : kTestCases1) {
    EXPECT_THAT(Solve1(tc.first), IsOkAndHolds(tc.second))
        << tc.first << " should be " << tc.second;
  }
}

const std::unordered_map<string, string> kTestCases2 = {
    {R"(
#...#
.....
.....
.....
#...#)",
     "1"},
    {R"(
.#...
....#
.....
#....
...#.)",
     "1"},
    {R"(
..#..
.....
#...#
.....
..#..)",
     "1"},
    {R"(
....#..
.......
#......
.......
......#
.......
..#....)",
     "1"},
    {R"(
#..#..#
.......
.......
#..#..#
.......
.......
#..#..#)",
     "6"},
    {R"(
..#....
....#..
.#....#
...#...
#....#.
..#....
....#..)",
     "6"},
    {R"(
#.###
.##.#
##.##
.#.#.
.##.#)",
     "5"},
    {R"(
#######
#######
#######
#######
#######
#######
#######)",
     "196"},
};

TEST(Day03Test, Solve2ReturnsCorrectValue) {
  for (auto tc : kTestCases2) {
    EXPECT_THAT(Solve2(tc.first), IsOkAndHolds(tc.second))
        << tc.first << " should be " << tc.second;
  }
}

}  // namespace
}  // namespace day03