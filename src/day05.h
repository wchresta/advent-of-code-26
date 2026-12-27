#pragma once

#include <absl/status/statusor.h>
#include <absl/strings/string_view.h>

#include <string>

namespace day05 {
using absl::StatusOr;
using absl::string_view;
using std::string;
string SolveDay();

StatusOr<string> Solve1(string_view);
StatusOr<int> Solve1Line(string_view);

StatusOr<string> Solve2(string_view);
StatusOr<int> Solve2Line(string_view);
}  // namespace day05
