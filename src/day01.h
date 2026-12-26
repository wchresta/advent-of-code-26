#pragma once

#include <absl/status/statusor.h>
#include <absl/strings/string_view.h>

#include <string>

namespace day01 {
using absl::StatusOr;
using absl::string_view;
using std::string;

string solveDay();

StatusOr<string> solve(string_view);

}  // namespace day01
