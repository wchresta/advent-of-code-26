#pragma once

#include <absl/functional/function_ref.h>
#include <absl/status/statusor.h>
#include <absl/strings/numbers.h>
#include <absl/strings/str_format.h>
#include <absl/strings/string_view.h>
#include <absl/types/span.h>

#include <optional>
#include <span>
#include <string>
#include <tuple>
#include <utility>
#include <variant>

namespace core::parser {
using absl::FunctionRef;
using absl::Span;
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

  template <typename F>
  auto AndThen(F f) const -> std::invoke_result_t<F, A> {
    using ParserB = std::invoke_result_t<F, A>;
    return ParserB(
        [p = *this, f = move(f)](string_view s) -> decltype(std::declval<ParserB>().run(s)) {
          auto r = p.run(s);
          if (!r) return std::nullopt;
          return f(move(r->value)).run(r->rest);
        });
  }

  template <typename F>
  auto Map(F f) const -> Parser<std::invoke_result_t<F, A>> {
    using B = std::invoke_result_t<F, A>;
    return Parser<B>([p = *this, f = move(f)](string_view s) -> Reply<B> {
      auto r = p.run(s);
      if (!r) return std::nullopt;
      return Success<B>(f(move(r->value)), r->rest);
    });
  }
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
          return Success(R{move(*slot)...}, s);
        },
        slots);
  });
}

template <typename A>
Parser<A> Choice(vector<Parser<A>> ps) {
  return Parser<A>([ps](string_view s) -> Reply<A> {
    for (auto p : ps) {
      auto result = p.run(s);
      if (!result) continue;
      return result;
    }
    return std::nullopt;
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

Parser<int> Digit();
Parser<int64_t> Int64();
Parser<int> Int();
Parser<char> Satisfy(std::function<bool(char)> ok);
Parser<char> Char(char c);
Parser<char> OneOf(span<char> cs);
Parser<char> OneOf(string cs);
Parser<string> String(string t);
Parser<string> Word();
Parser<string> NonEmpty(Parser<string> p);
Parser<char> Newline();

template <typename A>
Parser<vector<A>> Many(Parser<A> p) {
  return Parser<vector<A>>([p = move(p)](string_view s) -> Reply<vector<A>> {
    vector<A> as;
    while (true) {
      Reply<A> result = p.run(s);
      if (!result) return Success(move(as), s);
      as.push_back(move(result->value));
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

Parser<string> TakeWhile(std::function<bool(char)> ok);
Parser<string> TakeWhile1(std::function<bool(char)> ok);

template <typename A, typename S>
Parser<vector<A>> SepBy(Parser<A> p, Parser<S> s) {
  return Parser<vector<A>>([p = move(p), s = move(s)](string_view str) -> Reply<vector<A>> {
    auto result = Seq(p, Many(s >> p)).run(str);
    if (!result) return Success<vector<A>>({}, str);
    auto [head, as] = result->value;
    as.insert(as.begin(), head);
    return Success(move(as), result->rest);
  });
}

template <typename A, typename S>
Parser<vector<A>> SepBy1(Parser<A> p, Parser<S> s) {
  return Parser<vector<A>>([p = SepBy(move(p), move(s))](string_view str) -> Reply<vector<A>> {
    auto result = p.run(str);
    if (!result || result->value.empty()) return std::nullopt;
    return *result;
  });
}

template <typename A>
Parser<vector<A>> Lines(Parser<A> p) {
  return SepBy(p, Many1(Char('\n'))) << Many(Char('\n'));
}

template <typename A>
Parser<vector<A>> Lines1(Parser<A> p) {
  return SepBy1(p, Many1(Char('\n'))) << Many(Char('\n'));
}

template <typename A>
Parser<optional<A>> Option(Parser<A> p) {
  return Parser<optional<A>>([p = move(p)](string_view s) -> Reply<optional<A>> {
    auto result = p.run(s);
    if (!result) return Success<optional<A>>(std::nullopt, s);
    return Success<optional<A>>(move(result->value), move(result->rest));
  });
}

template <typename A>
StatusOr<A> ParseAll(Parser<A> a, string_view s) {
  const auto& result = a.run(s);
  if (!result) {
    return absl::InvalidArgumentError(StrFormat("Parsing failed: `%s`", s.substr(0, 10)));
  }
  if (result->rest != "") {
    return absl::InvalidArgumentError(
        StrFormat("Parser did not consume all input: `%s` is left", s.substr(0, 10)));
  }
  return move(result->value);
}

}  // namespace core::parser