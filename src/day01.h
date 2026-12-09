#pragma once

#include <absl/status/statusor.h>

#include <string>

namespace day01 {

std::string solveDay();

absl::StatusOr<std::string> solve(const std::string&);

}  // namespace day01
