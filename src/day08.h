#pragma once

#include <absl/status/statusor.h>
#include <absl/strings/string_view.h>

#include <string>

namespace day08 {
using absl::StatusOr;
using absl::string_view;
using std::string;
string SolveDay();

class PWParams {
 public:
  string seed;
  int64_t start;
  int64_t length;

  char Lookup(int64_t pos);
  string LookupFull();

 private:
  int64_t NBlock(int64_t pos);
  int64_t BlockStart(int64_t n);
};

StatusOr<string> Solve1(string_view);
StatusOr<string> Solve2(string_view);
}  // namespace day08
