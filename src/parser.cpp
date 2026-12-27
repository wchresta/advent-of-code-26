#include "parser.h"

#include <absl/strings/string_view.h>

#include <optional>
#include <string>
#include <string_view>
#include <utility>

namespace core::parser {
using absl::string_view;
using std::optional;
using std::string;

Parser<int> Digit() {
  return Parser<int>([](string_view s) -> Reply<int> {
    if (s.empty()) return std::nullopt;
    int d = s.front() - '0';
    if (d < 0 || d > 9) return std::nullopt;
    return Success(d, s.substr(1));
  });
}

Parser<int> Int() {
  return Parser<int>([](string_view s) -> Reply<int> {
    auto r = Many1(Digit()).run(s);
    if (!r) return std::nullopt;
    int value = 0;
    for (auto& d : r->value) {
      value *= 10;
      value += d;
    }
    return Success(value, r->rest);
  });
}

Parser<char> Satisfy(std::function<bool(char)> ok) {
  return Parser<char>([ok = std::move(ok)](string_view s) -> Reply<char> {
    if (s.empty()) return std::nullopt;
    char c = s.front();
    if (!ok(c)) {
      return std::nullopt;
    }
    return Success(c, s.substr(1));
  });
}

Parser<char> Char(char c) {
  return Parser<char>([c](string_view s) -> Reply<char> {
    if (s.empty()) return std::nullopt;
    if (s[0] == c) {
      return Success(c, s.substr(1));
    }
    return std::nullopt;
  });
}

Parser<string> String(string t) {
  return Parser<string>([t](string_view s) -> Reply<string> {
    if (s.starts_with(t)) {
      return Success(t, s.substr(t.length()));
    }
    return std::nullopt;
  });
}

Parser<string> NonEmpty(Parser<string> p) {
  return Parser<string>([p = std::move(p)](string_view s) -> Reply<string> {
    auto result = p.run(s);
    if (!result || result->value == "") return std::nullopt;
    return Success(std::move(result->value), std::move(result->rest));
  });
}

Parser<string> TakeWhile(std::function<bool(char)> ok) {
  return Parser<string>([ok = std::move(ok)](string_view s) -> Reply<string> {
    int i;
    for (i = 0; i < s.size() && ok(s[i]); ++i) {
    }
    return Success<string>(string(s.substr(0, i)), s.substr(i));
  });
}

Parser<string> TakeWhile1(std::function<bool(char)> ok) { return NonEmpty(TakeWhile(ok)); }

}  // namespace core::parser