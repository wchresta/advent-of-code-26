#pragma once

#include <absl/functional/function_ref.h>
#include <absl/status/status_macros.h>
#include <absl/status/statusor.h>
#include <absl/strings/str_format.h>
#include <absl/strings/str_split.h>
#include <absl/strings/string_view.h>

#include <cmath>
#include <concepts>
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

// A 2D position with int or double coordinates. Use Pos for integer positions
// and DPos for intermediate values that may be fractional.
template <typename T>
  requires std::same_as<T, int> || std::same_as<T, double>
struct BasicPos {
  T x{};
  T y{};

  // Explicit conversion between int and double positions.
  // int -> double is exact; double -> int rounds to the nearest integer.
  template <typename U>
  explicit operator BasicPos<U>() const {
    if constexpr (std::same_as<U, int> && std::same_as<T, double>) {
      return {static_cast<int>(std::lround(x)), static_cast<int>(std::lround(y))};
    } else {
      return {static_cast<U>(x), static_cast<U>(y)};
    }
  }

  friend bool operator==(const BasicPos&, const BasicPos&) = default;

  friend BasicPos operator+(BasicPos a, BasicPos b) { return {a.x + b.x, a.y + b.y}; }
  friend BasicPos operator-(BasicPos a) { return {-a.x, -a.y}; }
  friend BasicPos operator-(BasicPos a, BasicPos b) { return {a.x - b.x, a.y - b.y}; }
  friend BasicPos operator*(BasicPos a, T s) { return {a.x * s, a.y * s}; }
  friend BasicPos operator/(BasicPos a, T s) { return {a.x / s, a.y / s}; }
  friend BasicPos& operator+=(BasicPos& a, BasicPos b) {
    a.x += b.x;
    a.y += b.y;
    return a;
  }
  friend BasicPos& operator-=(BasicPos& a, BasicPos b) {
    a.x -= b.x;
    a.y -= b.y;
    return a;
  }

  // Scaling an integer position by a floating-point factor would silently
  // truncate the factor; convert to DPos first instead.
  template <std::floating_point U>
    requires std::integral<T>
  friend BasicPos operator*(BasicPos, U) = delete;
  template <std::floating_point U>
    requires std::integral<T>
  friend BasicPos operator/(BasicPos, U) = delete;

  template <typename H>
  friend H AbslHashValue(H h, const BasicPos& p) {
    return H::combine(std::move(h), p.x, p.y);
  }

  // Lets absl::StrCat, StrFormat("%v"), StrJoin and LOG print a position as "x,y".
  template <typename Sink>
  friend void AbslStringify(Sink& sink, const BasicPos& p) {
    absl::Format(&sink, "%v,%v", p.x, p.y);
  }
};

using Pos = BasicPos<int>;
using DPos = BasicPos<double>;

inline const Pos kPosZero{0, 0};
}  // namespace core