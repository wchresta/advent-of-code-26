#include "day04.h"

#include <absl/status/statusor.h>
#include <absl/strings/str_format.h>
#include <absl/strings/str_replace.h>
#include <absl/strings/string_view.h>

#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "core.h"

namespace day04 {
using absl::StatusOr;
using absl::StrFormat;
using absl::string_view;
using absl::StrReplaceAll;
using std::optional;
using std::string;
using std::vector;

string solveDay() {
  auto part1 = core::SolveFile("day04", solve1);
  auto part2 = core::SolveFile("day04", solve2);
  return StrFormat("%s\n%s", part1, part2);
}

StatusOr<string> solve1(string_view input) {
  return core::SolveLines<int>(input, solve1_line, core::SumAgg);
}

optional<vector<char>> find_len_block(string_view line, int len) {
  vector<char> block(len, '?');

  for (int i = 0; i < line.size(); ++i) {
    int imod = i % len;
    auto c = line[i];
    if (c == '?') continue;

    auto curr_c = block.at(imod);
    if (curr_c == '?') {
      block[imod] = c;
    } else if (curr_c != c) {
      // Found conflict.
      return std::nullopt;
    }
  }

  // Found no conflict; block is our solution.
  return std::move(block);
}

StatusOr<int> solve1_line(string_view line) {
  for (int len = 1; len < line.size(); ++len) {
    auto block = find_len_block(line, len);
    if (block.has_value()) {
      return block->size();
    }
  }
  // Found no block of the size len-1; so the solution is the full block.
  return line.size();
}

StatusOr<string> solve2(string_view input) {
  auto long_line = StrReplaceAll(input, {{"\n", ""}});
  auto soln = solve1_line(long_line);
  if (soln.ok()) {
    return StrFormat("%d", *soln);
  }
  return soln.status();
}

}  // namespace day04
