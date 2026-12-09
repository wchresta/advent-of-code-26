#pragma once

#include <string>
#include <absl/status/statusor.h>

namespace day01 {

std::string solveDay();

absl::StatusOr<std::string> solve(std::string);

}  // namespace day01
