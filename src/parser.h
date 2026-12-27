#pragma once

#include <absl/functional/function_ref.h>
#include <absl/status/statusor.h>
#include <absl/strings/numbers.h>
#include <absl/strings/str_format.h>
#include <absl/strings/string_view.h>

#include <optional>
#include <span>
#include <string>
#include <tuple>
#include <utility>
#include <variant>

namespace core::parser {
using absl::FunctionRef;
using absl::StatusOr;
using absl::StrFormat;
using absl::string_view;
using std::monostate;
using std::move;
using std::optional;
using std::span;
using std::string;
using std::tuple;
using std::vector;

template <typename A>
struct Success {
  A value;
  string_view rest;
};

template <typename A>
using Reply = optional<Success<A>>;

// A parser is a parser that might return an A, and a rest of a string.
template <typename A>
class Parser {
 public:
  std::function<Reply<A>(string_view)> run;
};

template <typename... As>
Parser<tuple<As...>> Seq(Parser<As>... ps) {
  using R = tuple<As...>;
  return Parser<R>([... ps = move(ps)](string_view s) -> Reply<R> {
    tuple<optional<As>...> slots;

    auto step = [&](const auto& p, auto& slot) -> bool {
      auto r = p.run(s);
      if (!r) return false;
      slot = move(r->value);
      s = r->rest;
      return true;
    };

    return std::apply(
        [&](auto&... slot) -> Reply<R> {
          if (!(step(ps, slot) && ...)) return std::nullopt;
          return Success(R{std::move(*slot)...}, s);
        },
        slots);
  });
}

template <typename A, typename B>
Parser<B> operator>>(Parser<A> a, Parser<B> b) {
  return Parser<B>([p = Seq(move(a), move(b))](string_view s) -> Reply<B> {
    auto result = p.run(s);
    if (!result) return std::nullopt;
    return Success(std::get<1>(move(result->value)), result->rest);
  });
};

template <typename A, typename B>
Parser<A> operator<<(Parser<A> a, Parser<B> b) {
  return Parser<A>([p = Seq(move(a), move(b))](string_view s) -> Reply<A> {
    auto result = p.run(s);
    if (!result) return std::nullopt;
    return Success(std::get<0>(move(result->value)), result->rest);
  });
};

template <typename A>
StatusOr<A> ParseAll(Parser<A> a, string_view s) {
  const auto& result = a.run(s);
  if (!result)
    return absl::InvalidArgumentError(StrFormat("Parsing failed: `%s`", s.substr(0, 10)));
  if (result->rest != "")
    return absl::InvalidArgumentError(
        StrFormat("Parser did not consume all input: `%s` is left", s.substr(0, 10)));
  return std::move(result->value);
}

Parser<int> Digit();
Parser<int> Int();
Parser<char> Satisfy(std::function<bool(char)> ok);
Parser<char> Char(char c);
Parser<string> String(string t);

template <typename A>
Parser<vector<A>> Many(Parser<A> p) {
  return Parser<vector<A>>([p = move(p)](string_view s) -> Reply<vector<A>> {
    vector<A> as;
    while (true) {
      Reply<A> result = p.run(s);
      if (!result) return Success(std::move(as), s);
      as.push_back(std::move(result->value));
      s = result->rest;
    }
  });
}

template <typename A>
Parser<vector<A>> Many1(Parser<A> p) {
  return Parser<vector<A>>([p = move(p)](string_view s) -> Reply<vector<A>> {
    auto result = Many(p).run(s);
    if (!result || result->value.empty()) return std::nullopt;
    return *result;
  });
}

}  // namespace core::parser