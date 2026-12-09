#include "day02.h"

#include <algorithm>
#include <absl/status/statusor.h>
#include <absl/status/status_macros.h>

#include <algorithm>
#include <string>

#include "core.h"

namespace day02 {

const std::array<char, 6> kWaypoints = {'r', 'o', 'y', 'g', 'b', 'v'};
const std::unordered_map<char, int> kWaypointIdx = {
  {'r', 0},
  {'o', 1},
  {'y', 2},
  {'g', 3},
  {'b', 4},
  {'v', 5},
};
const std::unordered_map<char, int> kSortValue = {
  {'r', 0},
  {'v', 1},
  {'b', 2},
  {'g', 3},
  {'y', 4},
  {'o', 5},
};

class Robot {
public:
  char WaypointAt(int pos) {
    return kWaypoints[((pos % 6) + 6) % 6];
  }

  absl::StatusOr<int> DistanceTo(int pos, char target) {
    auto it = kWaypointIdx.find(target);
    if (it == kWaypointIdx.end()) return absl::NotFoundError(absl::StrFormat("Character %c not found", target));
    int idx = it->second;
    int dist = (((idx-pos)%6)+6)%6;
    if (dist == 0) return 6;
    return dist;
  }

  absl::StatusOr<int> StepTo(char next) {
    ABSL_ASSIGN_OR_RETURN(int dist, DistanceTo(pos_, next));
    pos_ += dist;
    return dist;
  }
private:
  int pos_ = 0;
};

std::string solveDay() {
  auto part1 = core::SolveInput("day02", solve1);
  auto part2 = core::SolveInput("day02", solve2);
  return absl::StrFormat("%s\n%s", part1, part2);
}

absl::StatusOr<std::string> solve1(const std::string& program) {
  Robot r;
  int total_dist = 0;
  for (char next : program) {
    ABSL_ASSIGN_OR_RETURN(auto dist, r.StepTo(next));
    total_dist += dist;
  }
  return absl::StrFormat("%d", total_dist);
}

absl::StatusOr<std::string> solve2(const std::string& program) {
  std::string sorted_program = program;
  std::sort(sorted_program.begin(), sorted_program.end(), [](const char a, const char b) {
    return kSortValue.at(a) < kSortValue.at(b);
  });
  return solve1(sorted_program);
}
}  // namespace day02
