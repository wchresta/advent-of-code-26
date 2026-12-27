#pragma once

#include <absl/functional/function_ref.h>
#include <absl/status/status_macros.h>
#include <absl/status/statusor.h>
#include <absl/strings/str_split.h>
#include <absl/strings/string_view.h>

#include <string>
#include <vector>

namespace core {
using absl::FunctionRef;
using absl::Span;
using absl::StatusOr;
using absl::string_view;
using absl::StrSplit;
using std::string;
using std::type_identity_t;
using std::vector;

using StatusSolver = FunctionRef<StatusOr<string>(string_view)>;

template <typename T>
using LineSolver = StatusOr<T>(string_view);
template <typename T>
using LineAggregator = StatusOr<string>(Span<const T>);

template <typename T>
using Parser = StatusOr<T>(string_view);
template <typename T>
using PSolver = FunctionRef<StatusOr<string>(T)>;

StatusOr<std::vector<int>> FromIntLines(const string&);

StatusOr<string> ReadFile(const string&);
StatusOr<std::vector<int>> ReadIntsFromFile(const string&);

string SolveFile(const string&, StatusSolver);

template <typename T>
StatusOr<string> SolveLines(string_view input, LineSolver<T> solver, LineAggregator<T> agg) {
  auto lines = StrSplit(input, '\n', absl::SkipEmpty());
  vector<T> line_results;
  for (auto line : lines) {
    ABSL_ASSIGN_OR_RETURN(T line_result, solver(line));
    line_results.push_back(std::move(line_result));
  }
  return agg(std::move(line_results));
}

template <typename T>
StatusOr<string> ParseSolve(string_view input, Parser<T> parse, type_identity_t<PSolver<T>> solve) {
  ABSL_ASSIGN_OR_RETURN(T val, parse(input), _.SetAppend() << " during parsing");
  return solve(std::move(val));
}

StatusOr<string> SumAgg(Span<const int>);
}  // namespace core