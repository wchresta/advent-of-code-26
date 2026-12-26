#include "day03.h"

#include <absl/status/status_macros.h>
#include <absl/status/statusor.h>
#include <absl/strings/str_split.h>

#include <string>

#include "core.h"

namespace day03 {

class Map {
 public:
  static absl::StatusOr<Map> FromString(absl::string_view str) {
    Map m;
    std::vector<std::string> lines = absl::StrSplit(str, "\n");
    for (auto line : lines) {
      if (line == "") continue;
      if (m.size_ == 0) {
        m.size_ = line.size();
      } else if (m.size_ != line.size()) {
        return absl::InvalidArgumentError(absl::StrFormat("Not all lines have width %d", m.size_));
      }

      std::vector<bool> new_row;
      for (int x = 0; x < m.size_; ++x) {
        new_row.push_back(line[x] == '#');
      }
      m.data_.push_back(new_row);
    }
    if (m.data_.size() != m.size_) {
      return absl::InvalidArgumentError(absl::StrFormat("Input does not have %d height", m.size_));
    }
    return m;
  }

  int CountStraightSquares() {
    int count = 0;
    for (int y = 0; y < size_ - 1; ++y) {
      for (int x = 0; x < size_ - 1; ++x) {
        if (!data_[y][x]) continue;
        for (int off = 1; off < std::min(size_ - y, size_ - x); ++off) {
          if (data_[y + off][x] && data_[y][x + off] && data_[y + off][x + off]) {
            count++;
          }
        }
      }
    }
    return count;
  }

  int CountSquares() {
    int count = 0;
    /*
     *  v-(x,y)
     *  o--#-o  -
     *  |    |  |
     *  #    |  | s
     *  |    #  |
     *  |    |  |
     *  o-#--o  -
     *    |--| off
     */
    // Invariants: 0 <= x < size_, 0 <= y < size_
    for (int y = 0; y < size_ - 1; ++y) {
      for (int x = 0; x < size_ - 1; ++x) {
        // (x,y) is the top left of the outline square (marked in o above)
        for (int s = 1; s < std::min(size_ - x, size_ - y); ++s) {
          // s is the size of the outline square
          // bottom right: (x+s,y+s), so x+s < size_
          for (int off = 0; off < s; ++off) {
            // offset is the offset (counter clockwise) from the corner.
            // 0 <= off < s, where s=0 is the straight square.
            if (data_[y][x+off] && data_[y+off][x+s] && data_[y+s][x+s-off] && data_[y+s-off][x]) {
              count++;
            }
          }
        }
      }
    }
    return count;
  }

 private:
  int size_ = 0;
  std::vector<std::vector<bool>> data_ = {};
};

std::string solveDay() {
  auto part1 = core::SolveInput("day03", solve1);
  auto part2 = core::SolveInput("day03", solve2);
  return absl::StrFormat("%s\n%s", part1, part2);
}

absl::StatusOr<std::string> solve1(const std::string& input) {
  ABSL_ASSIGN_OR_RETURN(Map m, Map::FromString(input));
  return absl::StrFormat("%d", m.CountStraightSquares());
}

absl::StatusOr<std::string> solve2(const std::string& input) {
  ABSL_ASSIGN_OR_RETURN(Map m, Map::FromString(input));
  return absl::StrFormat("%d", m.CountSquares());
}
}  // namespace day03
