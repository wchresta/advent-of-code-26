#include "day05.h"

#include <absl/algorithm/container.h>
#include <absl/container/flat_hash_set.h>
#include <absl/functional/overload.h>
#include <absl/status/status.h>
#include <absl/status/status_macros.h>
#include <absl/status/statusor.h>
#include <absl/strings/numbers.h>
#include <absl/strings/str_format.h>
#include <absl/strings/string_view.h>

#include <string>
#include <string_view>
#include <utility>
#include <variant>
#include <vector>

#include "core.h"

namespace day05 {
using absl::flat_hash_set;
using absl::StatusOr;
using absl::StrFormat;
using absl::string_view;
using absl::StrSplit;
using std::string;
using std::variant;
using std::vector;

string SolveDay() {
  auto part1 = core::SolveFile("day05", Solve1);
  auto part2 = core::SolveFile("day05", Solve2);
  return StrFormat("%s\n%s", part1, part2);
}
struct App {
  int digit;
};
struct Mul {
  int val;
};
struct Div {
  int val;
};
struct Rep {
  int from;
  int to;
};
struct Oct {};
struct Bkp {};

template <typename Sink>
void AbslStringify(Sink& s, const App& b) {
  absl::Format(&s, "App(%d)", b.digit);
}
template <typename Sink>
void AbslStringify(Sink& s, const Mul& b) {
  absl::Format(&s, "Mul(%d)", b.val);
}
template <typename Sink>
void AbslStringify(Sink& s, const Div& b) {
  absl::Format(&s, "Div(%d)", b.val);
}
template <typename Sink>
void AbslStringify(Sink& s, const Rep& b) {
  absl::Format(&s, "Rep(%d->%d)", b.from, b.to);
}
template <typename Sink>
void AbslStringify(Sink& s, const Oct&) {
  s.Append("Oct");
}
template <typename Sink>
void AbslStringify(Sink& s, const Bkp&) {
  s.Append("Bkp");
}

using Button = variant<App, Mul, Div, Rep, Oct, Bkp>;
template <typename Sink>
void AbslStringify(Sink& s, const Button& btn) {
  std::visit([&](const auto& b) { AbslStringify(s, b); }, btn);
}

StatusOr<int> Apply(int status, const Button& btn) {
  return std::visit(absl::Overload{[status](const App& a) { return 10 * status + a.digit; },
                                   [status](const Mul& m) { return status * m.val; },
                                   [status](const Div& d) { return status / d.val; },
                                   [status](const Rep& r) {
                                     if (status == 0 && r.from == 0) return r.to;
                                     int s = status;
                                     int result = 0;
                                     int place = 1;
                                     while (s > 0) {
                                       int digit = s % 10;
                                       if (digit == r.from) digit = r.to;
                                       result += place * digit;
                                       place *= 10;
                                       s /= 10;
                                     }
                                     return result;
                                   },
                                   [status](const Oct& o) {
                                     int s = status;
                                     int result = 0;
                                     int place = 1;
                                     while (s > 0) {
                                       result += (s % 8) * place;
                                       place *= 10;
                                       s /= 8;
                                     }
                                     return result;
                                   },
                                   [status](const Bkp& _) { return status / 10; }},
                    btn);
}

StatusOr<int> ParseInt(string_view input) {
  int val;
  if (!absl::SimpleAtoi(input, &val)) {
    return absl::InvalidArgumentError(StrFormat("Unable to parse %s as a number", input));
  }
  return val;
}

StatusOr<Button> ParseButton(string_view input) {
  if (input == "[oct]") return Oct();
  if (input == "[bksp]") return Bkp();

  if (input.starts_with("[*")) {
    ABSL_ASSIGN_OR_RETURN(auto val, ParseInt(input.substr(2, 1)));
    return Mul(val);
  }
  if (input.starts_with("[/")) {
    ABSL_ASSIGN_OR_RETURN(auto val, ParseInt(input.substr(2, 1)));
    if (val == 0) {
      return absl::InvalidArgumentError("Cannot use 0 as a divisor for button");
    }
    return Div(val);
  }
  // Only [A->B] is left now
  if (input.substr(2, 2) == "->") {
    ABSL_ASSIGN_OR_RETURN(auto from, ParseInt(input.substr(1, 1)));
    ABSL_ASSIGN_OR_RETURN(auto to, ParseInt(input.substr(4, 1)));
    return Rep(from, to);
  }

  if (input.size() == 3 && input[0] == '[' && input[2] == ']') {
    ABSL_ASSIGN_OR_RETURN(auto val, ParseInt(input.substr(1, 1)));
    return App(val);
  }

  return absl::InvalidArgumentError(StrFormat("Unable to parse button %s", input));
}

StatusOr<vector<Button>> ParseButtons(string_view input) {
  auto but_string = StrSplit(input, " ", absl::SkipEmpty());
  vector<Button> buttons;
  for (auto bs : but_string) {
    ABSL_ASSIGN_OR_RETURN(Button but, ParseButton(bs));
    buttons.push_back(std::move(but));
  }
  return buttons;
}

StatusOr<string> PSolve1(vector<Button> btns) {
  flat_hash_set<int> seen;
  for (auto b1 : btns) {
    for (auto b2 : btns) {
      for (auto b3 : btns) {
        ABSL_ASSIGN_OR_RETURN(int status, Apply(0, b1));
        seen.insert(status);
        ABSL_ASSIGN_OR_RETURN(status, Apply(status, b2));
        seen.insert(status);
        ABSL_ASSIGN_OR_RETURN(status, Apply(status, b3));
        seen.insert(status);
      }
    }
  }

  int sum = absl::c_accumulate(seen, 0);
  return StrFormat("%d", sum);
}

StatusOr<string> Solve1(string_view input) {
  return core::ParseSolve(input, ParseButtons, PSolve1);
}

StatusOr<string> PSolve2(vector<Button> btns) {
  flat_hash_set<int> seen;

  vector<int> queue({0});
  while (!queue.empty()) {
    auto curr = queue.back();
    queue.pop_back();
    seen.insert(curr);

    for (auto b : btns) {
      ABSL_ASSIGN_OR_RETURN(int next, Apply(curr, b));
      if (next > 9999) continue;
      if (!seen.contains(next)) queue.push_back(next);
    }
  }

  int sum = absl::c_accumulate(seen, 0);
  return StrFormat("%d", sum);
}

StatusOr<string> Solve2(string_view input) {
  return core::ParseSolve(input, ParseButtons, PSolve2);
}

}  // namespace day05
