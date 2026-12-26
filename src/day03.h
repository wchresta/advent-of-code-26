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

string solveDay();
StatusOr<vector<bool>> solve_line(string_view);

StatusOr<string> solve1(string_view);
StatusOr<string> solve1_agg(Span<const vector<bool>>);

StatusOr<string> solve2(string_view);
StatusOr<string> solve2_agg(Span<const vector<bool>>);
}  // namespace day03