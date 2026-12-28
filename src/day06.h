#pragma once

#include <absl/status/statusor.h>
#include <absl/strings/str_format.h>
#include <absl/strings/string_view.h>

#include <string>
#include <unordered_map>

#include "core.h"

namespace day06 {
using absl::StatusOr;
using absl::string_view;
using core::IPos;
using std::string;
using std::unordered_map;

using PosMap = unordered_map<int, IPos>;

string SolveDay();

StatusOr<string> Solve1(string_view);
StatusOr<string> Solve2(const PosMap&, int, string_view);
}  // namespace day06
