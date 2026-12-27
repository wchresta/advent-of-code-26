#include "day01.h"

#include <absl/container/flat_hash_map.h>
#include <absl/status/status.h>
#include <absl/status/statusor.h>
#include <absl/strings/numbers.h>
#include <absl/strings/str_format.h>
#include <absl/strings/string_view.h>
#include <absl/types/span.h>

#include <algorithm>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "core.h"

namespace day01 {
using absl::Span;
using absl::StatusOr;
using absl::StrFormat;
using absl::string_view;
using std::string;
using std::vector;

string solveDay() { return core::SolveFile("day01", solve); }

StatusOr<string> solve(string_view input) {
  return core::SolveLines<int>(input, solve_line, solve_agg);
}

StatusOr<int> solve_line(string_view line) {
  int num = 0;
  if (!absl::SimpleAtoi(line, &num)) {
    return absl::InvalidArgumentError(StrFormat("Line `%s` is not a number", line));
  }
  return num;
}

StatusOr<string> solve_agg(Span<const int> nums) {
  if (nums.size() < 3) return absl::InvalidArgumentError("Need at least 3 numbers");

  absl::flat_hash_map<int, int> num_counts;
  for (int num : nums) {
    num_counts[num]++;
  }
  vector<std::pair<int, int>> entries(num_counts.begin(), num_counts.end());
  std::partial_sort(entries.begin(), entries.begin() + 3, entries.end(),
                    [](const auto& a, const auto& b) { return a.second > b.second; });
  auto max_product = 1;
  for (int i = 0; i < 3; ++i) max_product *= entries[i].first;

  std::partial_sort(entries.begin(), entries.begin() + 3, entries.end(),
                    [](const auto& a, const auto& b) { return a.second < b.second; });
  auto min_product = 1;
  for (int i = 0; i < 3; ++i) min_product *= entries[i].first;

  return StrFormat("%d\n%d", max_product, min_product);
}

}  // namespace day01
