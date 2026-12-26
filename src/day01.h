#pragma once

#include <absl/status/statusor.h>
#include <absl/strings/string_view.h>
#include <absl/types/span.h>

#include <string>

namespace day01 {
using absl::Span;
using absl::StatusOr;
using absl::string_view;
using std::string;

string solveDay();

StatusOr<string> solve(string_view);
StatusOr<int> solve_line(string_view);
StatusOr<string> solve_agg(Span<const int>);

}  // namespace day01
