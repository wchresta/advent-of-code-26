#include "day07.h"

#include <absl/status/statusor.h>
#include <absl/strings/str_format.h>

#include <cstdlib>
#include <iostream>
#include <optional>
#include <ostream>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#include "core.h"
#include "parser.h"

namespace day07 {
using absl::StatusOr;
using absl::StrFormat;
using absl::string_view;
using core::DPos;
using core::IPos;
using core::parser::Char;
using core::parser::Choice;
using core::parser::Int;
using core::parser::Lines;
using core::parser::ParseAll;
using core::parser::Parser;
using core::parser::Reply;
using core::parser::Seq;
using core::parser::String;
using core::parser::Word;
using std::make_from_tuple;
using std::optional;
using std::string;
using std::string_view;
using std::unordered_map;
using std::vector;

string SolveDay() { return core::SolveFile("day07", Solve); }

// Views into the input text: only valid while the input string is alive.
using Input = LocationRecipes;

Parser<Recipe> ParseRecipe() {
  auto parse_pos =
      Seq(Int() << Char(','), Int()).Map([](auto t) { return make_from_tuple<IPos>(t); });

  auto recipe = [parse_pos](string var) {
    return Choice<Recipe>({
        (String("at ") >> parse_pos).Map([&](IPos pos) -> Recipe {
          return Recipe({{var, 1.0}}, static_cast<DPos>(pos));
        }),
        (String("between ") >> Seq(Word() << String(" and "), Word())).Map([&](auto t) -> Recipe {
          auto [left, right] = t;
          return Recipe({{var, -2}, {left, 1}, {right, 1}});
        }),
        Seq(parse_pos << String(" from "), Word()).Map([var](auto t) -> Recipe {
          auto [diff, ref] = t;
          return Recipe({{var, 1}, {ref, -1}}, static_cast<DPos>(diff));
        }),
    });
  };
  return (Word() << String(" is ")).AndThen(recipe);
}

StatusOr<Input> ParseInput(string_view input) {
  return ParseAll<Input>(Lines(ParseRecipe()), input);
}

class Resolver {
 public:
  explicit Resolver(LocationRecipes rs) : recipes_(std::move(rs)) {}

  void Solve() {
    std::unordered_set<string> vars_to_eliminate;
    for (auto r : recipes_) {
      for (auto it : r.terms) {
        vars_to_eliminate.insert(it.first);
      }
    }

    // Never elminiate the two variables we want to solve for.
    vars_to_eliminate.erase("X");
    vars_to_eliminate.erase("SHOVEL");

    // Gaussian elimination
    std::unordered_set<int> used_recipes;
    for (auto v : vars_to_eliminate) {
      for (int i = 0; i < recipes_.size(); ++i) {
        if (used_recipes.contains(i)) continue;  // Never use a recipe twice

        const auto& r = recipes_[i];
        // Check if recipe contains v
        auto vt = r.terms.find(v);
        if (vt == r.terms.end() || std::abs(vt->second) < kEps) continue;

        used_recipes.insert(i);

        // Subsitute X everywhere
        for (auto& k : recipes_) {
          if (&r == &k) continue;              // Never re-write itself
          if (!k.terms.contains(v)) continue;  // Nothing to re-write
          k -= r * (k.terms[v] / vt->second);
        }
        break;
      }
    }

    // Find values
    for (auto r : recipes_) {
      if (r.terms.size() != 1) continue;
      auto it = r.terms.begin();
      if (it->second != 0) values_[it->first] = static_cast<IPos>(r.c / it->second);
    }
  }

  optional<IPos> Value(string var) {
    if (values_.contains(var)) return values_[var];
    return std::nullopt;
  }

  unordered_map<string, IPos> Values() { return values_; }

 private:
  LocationRecipes recipes_;
  unordered_map<string, IPos> values_ = {};
};

StatusOr<string> PSolve(LocationRecipes rs) {
  auto r = Resolver(rs);
  std::cout << "Have " << r.Values().size() << " values before Solve" << std::endl;
  r.Solve();
  std::cout << "Have " << r.Values().size() << " values after Solve" << std::endl;
  return StrFormat("%v\n%v", r.Value("SHOVEL").value_or(core::kPosZero),
                   r.Value("X").value_or(core::kPosZero));
}

StatusOr<string> Solve(string_view input) { return core::ParseSolve(input, ParseInput, PSolve); }

}  // namespace day07
