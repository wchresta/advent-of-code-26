#pragma once

#include <absl/status/statusor.h>
#include <absl/strings/string_view.h>

#include <string>

namespace day05 {
using absl::StatusOr;
using absl::string_view;
using std::string;
string solveDay();

StatusOr<string> solve1(string_view);
StatusOr<int> solve1_line(string_view);

StatusOr<string> solve2(string_view);
StatusOr<int> solve2_line(string_view);
}  // namespace day05
