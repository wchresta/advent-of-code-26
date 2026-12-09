#pragma once

#include <absl/status/statusor.h>

#include <string>
#include <vector>

namespace core {
using StatusSolver = absl::StatusOr<std::string>(const std::string&);

absl::StatusOr<std::vector<int>> FromIntLines(const std::string& str);

absl::StatusOr<std::string> ReadInput(const std::string& name);
absl::StatusOr<std::vector<int>> ReadIntLines(const std::string& name);

std::string SolveInput(const std::string& name, StatusSolver solver);
}  // namespace core