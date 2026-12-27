#include "day03.h"

#include <absl/status/status.h>
#include <absl/status/status_macros.h>
#include <absl/status/statusor.h>
#include <absl/strings/str_format.h>
#include <absl/strings/string_view.h>
#include <absl/types/span.h>

#include <algorithm>
#include <string>
#include <string_view>
#include <vector>

#include "core.h"

namespace day03 {
using absl::Span;
using absl::StatusOr;
using absl::StrFormat;
using absl::string_view;
using std::string;
using std::vector;

class Map {
 public:
  static StatusOr<Map> FromRows(Span<const vector<bool>> rows) {
    Map m;
    for (const vector<bool>& row : rows) {
      if (m.size_ == 0) {
        m.size_ = row.size();
      } else if (m.size_ != row.size()) {
        return absl::InvalidArgumentError(StrFormat("Not all lines have width %d", m.size_));
      }
      m.data_.push_back(row);
    }
    if (m.data_.size() != m.size_) {
      return absl::InvalidArgumentError(StrFormat("Input does not have %d height", m.size_));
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
            if (data_[y][x + off] && data_[y + off][x + s] && data_[y + s][x + s - off] &&
                data_[y + s - off][x]) {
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
  vector<vector<bool>> data_ = {};
};

string solveDay() {
  auto part1 = core::SolveFile("day03", solve1);
  auto part2 = core::SolveFile("day03", solve2);
  return StrFormat("%s\n%s", part1, part2);
}

StatusOr<vector<bool>> solve_line(string_view line) {
  vector<bool> row;
  for (char c : line) row.push_back(c == '#');
  return row;
}

StatusOr<string> solve1(string_view input) {
  return core::SolveLines<vector<bool>>(input, solve_line, solve1_agg);
}

StatusOr<string> solve1_agg(Span<const vector<bool>> rows) {
  ABSL_ASSIGN_OR_RETURN(Map m, Map::FromRows(rows));
  return StrFormat("%d", m.CountStraightSquares());
}

StatusOr<string> solve2(string_view input) {
  return core::SolveLines<vector<bool>>(input, solve_line, solve2_agg);
}

StatusOr<string> solve2_agg(Span<const vector<bool>> rows) {
  ABSL_ASSIGN_OR_RETURN(Map m, Map::FromRows(rows));
  return StrFormat("%d", m.CountSquares());
}
}  // namespace day03
