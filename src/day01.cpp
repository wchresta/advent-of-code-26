#include "day01.h"

#include <absl/container/flat_hash_map.h>
#include <absl/status/status_macros.h>
#include <absl/status/statusor.h>
#include <absl/strings/str_format.h>

#include <string>
#include <vector>

#include "core.h"

namespace day01 {

std::string solveDay() { return core::SolveInput("day01", solve); }

absl::StatusOr<std::string> solve(const std::string& input) {
  ABSL_ASSIGN_OR_RETURN(std::vector<int> nums, core::FromIntLines(input));
  if (nums.size() < 3) return absl::InvalidArgumentError("Need at least 3 numbers");

  absl::flat_hash_map<int, int> num_counts;
  for (int num : nums) {
    num_counts[num]++;
  }
  std::vector<std::pair<int, int>> entries(num_counts.begin(), num_counts.end());
  std::partial_sort(entries.begin(), entries.begin() + 3, entries.end(),
                    [](const auto& a, const auto& b) { return a.second > b.second; });
  auto max_product = 1;
  for (int i = 0; i < 3; ++i) max_product *= entries[i].first;

  std::partial_sort(entries.begin(), entries.begin() + 3, entries.end(),
                    [](const auto& a, const auto& b) { return a.second < b.second; });
  auto min_product = 1;
  for (int i = 0; i < 3; ++i) min_product *= entries[i].first;

  return absl::StrFormat("%d\n%d", max_product, min_product);
}

}  // namespace day01
