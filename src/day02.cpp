#include "day02.h"

#include <absl/status/status.h>
#include <absl/status/status_macros.h>
#include <absl/status/statusor.h>
#include <absl/strings/str_format.h>
#include <absl/strings/string_view.h>

#include <algorithm>
#include <array>
#include <string>
#include <string_view>
#include <unordered_map>

#include "core.h"

namespace day02 {
using absl::StatusOr;
using absl::StrFormat;
using absl::string_view;
using std::string;

const std::array<char, 6> kWaypoints = {'r', 'o', 'y', 'g', 'b', 'v'};
const std::unordered_map<char, int> kWaypointIdx = {
    {'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5},
};
const std::unordered_map<char, int> kSortValue = {
    {'r', 0}, {'v', 1}, {'b', 2}, {'g', 3}, {'y', 4}, {'o', 5},
};

class Robot {
 public:
  char WaypointAt(int pos) { return kWaypoints[((pos % 6) + 6) % 6]; }

  StatusOr<int> DistanceTo(int pos, char target) {
    auto it = kWaypointIdx.find(target);
    if (it == kWaypointIdx.end())
      return absl::NotFoundError(StrFormat("Character %c not found", target));
    int idx = it->second;
    int dist = (((idx - pos) % 6) + 6) % 6;
    if (dist == 0) return 6;
    return dist;
  }

  StatusOr<int> StepTo(char next) {
    ABSL_ASSIGN_OR_RETURN(int dist, DistanceTo(pos_, next));
    pos_ += dist;
    return dist;
  }

 private:
  int pos_ = 0;
};

string SolveDay() {
  auto part1 = core::SolveFile("day02", Solve1);
  auto part2 = core::SolveFile("day02", Solve2);
  return StrFormat("%s\n%s", part1, part2);
}

StatusOr<string> Solve1(string_view input) {
  return core::SolveLines<int>(input, Solve1Line, core::SumAgg);
}

StatusOr<int> Solve1Line(string_view program) {
  Robot r;
  int total_dist = 0;
  for (char next : program) {
    ABSL_ASSIGN_OR_RETURN(auto dist, r.StepTo(next));
    total_dist += dist;
  }
  return total_dist;
}

StatusOr<string> Solve2(string_view input) {
  return core::SolveLines<int>(input, Solve2Line, core::SumAgg);
}

StatusOr<int> Solve2Line(string_view program) {
  string sorted_program(program);
  std::sort(sorted_program.begin(), sorted_program.end(),
            [](const char a, const char b) { return kSortValue.at(a) < kSortValue.at(b); });
  return Solve1Line(sorted_program);
}
}  // namespace day02
