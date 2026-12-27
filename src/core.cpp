#include "core.h"

#include <absl/algorithm/container.h>
#include <absl/status/status.h>
#include <absl/status/status_macros.h>
#include <absl/status/statusor.h>
#include <absl/strings/numbers.h>
#include <absl/strings/str_split.h>

#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace core {
using absl::StatusOr;
using absl::StrFormat;
using absl::StrSplit;
using std::string;
using std::vector;

StatusOr<vector<int>> FromIntLines(const string& str) {
  vector<int> ints;
  auto lines = StrSplit(str, '\n');
  for (auto line : lines) {
    int num = 0;
    if (line == "") continue;
    if (!absl::SimpleAtoi(line, &num)) {
      return absl::InvalidArgumentError(StrFormat("Line `%s` is not a number", line));
    }
    ints.push_back(num);
  }
  return ints;
}

StatusOr<string> ReadFile(const string& name) {
  auto path = StrFormat("inputs/%s", name);
  std::ifstream file(path);
  if (!file.is_open()) {
    return absl::NotFoundError(StrFormat("file `%s` not found", path));
  }
  std::stringstream ss;
  ss << file.rdbuf();
  return ss.str();
}

StatusOr<vector<int>> ReadIntsFromFile(const string& name) {
  ABSL_ASSIGN_OR_RETURN(auto input, ReadFile(name));
  return FromIntLines(input);
}

string SolveFile(const string& name, StatusSolver solve) {
  auto input = core::ReadFile(name);
  if (!input.ok()) return StrFormat("InputError: %v", input.status().message());
  auto soln = solve(input.value());
  return soln.value_or(StrFormat("SolveError: %v", soln.status().message()));
}

StatusOr<string> SumAgg(Span<const int> nums) {
  return StrFormat("%d", absl::c_accumulate(nums, 0));
}

}  // namespace core
