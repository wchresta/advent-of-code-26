#include "core.h"

#include <absl/status/status_macros.h>
#include <absl/status/statusor.h>
#include <absl/strings/numbers.h>
#include <absl/strings/str_split.h>

#include <fstream>
#include <string>
#include <vector>

namespace core {
absl::StatusOr<std::vector<int>> FromIntLines(const std::string& str) {
  std::vector<int> ints;
  auto lines = absl::StrSplit(str, '\n');
  for (auto line : lines) {
    int num = 0;
    if (line == "") continue;
    if (!absl::SimpleAtoi(line, &num)) {
      return absl::InvalidArgumentError(absl::StrFormat("Line `%s` is not a number", line));
    }
    ints.push_back(num);
  }
  return ints;
}

absl::StatusOr<std::string> ReadInput(const std::string& name) {
  auto path = absl::StrFormat("inputs/%s", name);
  std::ifstream file(path);
  if (!file.is_open()) {
    return absl::NotFoundError(absl::StrFormat("file `%s` not found", path));
  }
  std::stringstream ss;
  ss << file.rdbuf();
  return ss.str();
}

absl::StatusOr<std::vector<int>> ReadIntLines(const std::string& name) {
  ABSL_ASSIGN_OR_RETURN(auto input, ReadInput(name));
  return FromIntLines(input);
}

std::string SolveInput(const std::string& name, StatusSolver solve) {
  auto input = core::ReadInput("day01");
  if (!input.ok()) return absl::StrFormat("InputError: %v", input.status().message());
  auto soln = solve(input.value());
  return soln.value_or(absl::StrFormat("SolveError: %v", soln.status().message()));
}
}  // namespace core
