#pragma once

#include <absl/status/statusor.h>
#include <absl/strings/string_view.h>
#include <absl/types/span.h>

#include <string>
#include <vector>

namespace day03 {
using absl::Span;
using absl::StatusOr;
using absl::string_view;
using std::string;
using std::vector;

string SolveDay();
StatusOr<vector<bool>> SolveLine(string_view);

StatusOr<string> Solve1(string_view);
StatusOr<string> Solve1Agg(Span<const vector<bool>>);

StatusOr<string> Solve2(string_view);
StatusOr<string> Solve2Agg(Span<const vector<bool>>);
}  // namespace day03