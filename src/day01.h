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

string SolveDay();

StatusOr<string> Solve(string_view);
StatusOr<int> SolveLine(string_view);
StatusOr<string> SolveAgg(Span<const int>);

}  // namespace day01
