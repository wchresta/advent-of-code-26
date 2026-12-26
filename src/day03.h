#pragma once

#include <absl/status/statusor.h>

#include <string>

namespace day03 {
std::string solveDay();
absl::StatusOr<std::string> solve1(const std::string&);
absl::StatusOr<std::string> solve2(const std::string&);
}  // namespace day03