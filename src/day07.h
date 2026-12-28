#pragma once

#include <absl/status/statusor.h>
#include <absl/strings/str_format.h>
#include <absl/strings/str_join.h>
#include <absl/strings/string_view.h>

#include <cmath>
#include <string>
#include <variant>

#include "core.h"

namespace day07 {
using absl::StatusOr;
using absl::string_view;
using core::IPos;
using std::string;
using std::variant;
using std::vector;

string SolveDay();

const double kEps = 1e-10;

struct Recipe {
  // X + Y + Z = Const
  std::unordered_map<string, double> terms;
  core::DPos c{};

  template <typename Sink>
  friend void AbslStringify(Sink& sink, const Recipe& r) {
    vector<string> terms;
    for (auto t : r.terms) {
      string out;
      if (t.second != 1) absl::StrAppend(&out, t.second, "*");
      absl::StrAppend(&out, t.first);
      terms.push_back(out);
    }
    absl::Format(&sink, "%v = %v", absl::StrJoin(terms, " + "), r.c);
  }

  friend Recipe operator+(const Recipe& a, const Recipe& b) {
    Recipe r = a;
    for (const auto& [name, factor] : b.terms) {
      double f = r.terms[name] + factor;
      if (std::abs(f) > kEps) {
        r.terms[name] = f;
      } else {
        r.terms.erase(name);
      }
    }
    r.c += b.c;
    return r;
  }
  friend Recipe operator-(const Recipe& a, const Recipe& b) {
    Recipe r = a;
    for (const auto& [name, factor] : b.terms) {
      double f = r.terms[name] - factor;
      if (std::abs(f) > kEps) {
        r.terms[name] = f;
      } else {
        r.terms.erase(name);
      }
    }
    r.c -= b.c;
    return r;
  }
  friend void operator+=(Recipe& a, const Recipe& b) {
    for (const auto& [name, factor] : b.terms) {
      a.terms[name] += factor;
      if (std::abs(a.terms[name]) < kEps) a.terms.erase(name);
    }
    a.c += b.c;
  }
  friend void operator-=(Recipe& a, const Recipe& b) {
    for (const auto& [name, factor] : b.terms) {
      a.terms[name] -= factor;
      if (std::abs(a.terms[name]) < kEps) a.terms.erase(name);
    }
    a.c -= b.c;
  }
  friend Recipe operator*(const Recipe& a, double k) {
    Recipe r = a;
    for (const auto& [name, factor] : a.terms) {
      double f = factor * k;
      if (std::abs(f) > kEps) {
        r.terms[name] = f;
      } else {
        r.terms.erase(name);
      }
    }
    r.c = a.c * k;
    return r;
  }
  friend Recipe operator/(const Recipe& a, double k) {
    Recipe r = a;
    for (const auto& [name, factor] : a.terms) {
      double f = factor / k;
      if (std::abs(f) > kEps) {
        r.terms[name] = f;
      } else {
        r.terms.erase(name);
      }
    }
    r.c = a.c / k;
    return r;
  }
};

using LocationRecipes = vector<Recipe>;

StatusOr<string> Solve(string_view);
}  // namespace day07
