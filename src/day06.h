#pragma once

#include <absl/status/statusor.h>
#include <absl/strings/str_format.h>
#include <absl/strings/string_view.h>

#include <string>
#include <unordered_map>

namespace day06 {
using absl::StatusOr;
using absl::string_view;
using std::string;
using std::unordered_map;

struct Pos {
  int x;
  int y;

  // Lets absl::StrCat, StrFormat("%v"), StrJoin and LOG print a Pos as "(x,y)".
  template <typename Sink>
  friend void AbslStringify(Sink& sink, const Pos& p) {
    absl::Format(&sink, "%d,%d", p.x, p.y);
  }
};

Pos operator+(Pos, Pos);
Pos operator-(Pos, Pos);

using PosMap = unordered_map<int, Pos>;

string SolveDay();

StatusOr<string> Solve1(string_view);
StatusOr<string> Solve2(const PosMap&, int, string_view);
}  // namespace day06
