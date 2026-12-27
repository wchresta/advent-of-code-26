#include "parser.h"

#include <absl/status/status.h>
#include <absl/status/status_matchers.h>
#include <gtest/gtest.h>

#include "gmock/gmock.h"

namespace core::parser {
namespace {

using ::absl_testing::IsOkAndHolds;
using ::absl_testing::StatusIs;
using ::testing::ElementsAre;
using ::testing::IsEmpty;

// Digit

TEST(DigitTest, ParsesSingleDigit) {
  auto r = Digit().run("7abc");
  ASSERT_TRUE(r.has_value());
  EXPECT_EQ(r->value, 7);
  EXPECT_EQ(r->rest, "abc");
}

TEST(DigitTest, FailsOnNonDigit) { EXPECT_FALSE(Digit().run("x1").has_value()); }

TEST(DigitTest, FailsOnEmpty) { EXPECT_FALSE(Digit().run("").has_value()); }

// Int

TEST(IntTest, ParsesDigits) {
  auto r = Int().run("127abc");
  ASSERT_TRUE(r.has_value());
  EXPECT_EQ(r->value, 127);
  EXPECT_EQ(r->rest, "abc");
}

TEST(IntTest, ParsesPlusSignDigits) {
  auto r = Int().run("+123");
  ASSERT_TRUE(r.has_value());
  EXPECT_EQ(r->value, 123);
  EXPECT_EQ(r->rest, "");
}

TEST(IntTest, ParsesNegativeSignDigits) {
  auto r = Int().run("-123");
  ASSERT_TRUE(r.has_value());
  EXPECT_EQ(r->value, -123);
  EXPECT_EQ(r->rest, "");
}

TEST(IntTest, FailsOnNonDigit) { EXPECT_FALSE(Int().run("x1").has_value()); }

TEST(IntTest, FailsOnEmpty) { EXPECT_FALSE(Int().run("").has_value()); }

// Satisfy

TEST(SatisfyTest, AcceptsMatchingChar) {
  auto r = Satisfy([](char c) { return c == 'a'; }).run("ab");
  ASSERT_TRUE(r.has_value());
  EXPECT_EQ(r->value, 'a');
  EXPECT_EQ(r->rest, "b");
}

TEST(SatisfyTest, RejectsNonMatchingChar) {
  EXPECT_FALSE(Satisfy([](char c) { return c == 'a'; }).run("ba").has_value());
}

TEST(SatisfyTest, FailsOnEmpty) {
  EXPECT_FALSE(Satisfy([](char) { return true; }).run("").has_value());
}

// String

TEST(StringTest, MatchesPrefix) {
  auto r = String("foo").run("foobar");
  ASSERT_TRUE(r.has_value());
  EXPECT_EQ(r->value, "foo");
  EXPECT_EQ(r->rest, "bar");
}

TEST(StringTest, FailsOnMismatch) { EXPECT_FALSE(String("foo").run("fob").has_value()); }

TEST(StringTest, FailsOnShortInput) { EXPECT_FALSE(String("foo").run("fo").has_value()); }

// Many

TEST(ManyTest, CollectsRepeatedMatches) {
  auto r = Many(Digit()).run("123x");
  ASSERT_TRUE(r.has_value());
  EXPECT_THAT(r->value, ElementsAre(1, 2, 3));
  EXPECT_EQ(r->rest, "x");
}

TEST(ManyTest, SucceedsWithZeroMatches) {
  auto r = Many(Digit()).run("x");
  ASSERT_TRUE(r.has_value());
  EXPECT_THAT(r->value, IsEmpty());
  EXPECT_EQ(r->rest, "x");
}

// Many1

TEST(Many1Test, CollectsRepeatedMatches) {
  auto r = Many1(Digit()).run("123x");
  ASSERT_TRUE(r.has_value());
  EXPECT_THAT(r->value, ElementsAre(1, 2, 3));
  EXPECT_EQ(r->rest, "x");
}

TEST(Many1Test, FailsWithZeroMatches) {
  auto r = Many1(Digit()).run("x");
  EXPECT_FALSE(r.has_value());
}

// TakeWhile

TEST(TakeWhileTest, CollectsRepeatedMatches) {
  auto r = TakeWhile([](char c) { return c == 'x'; }).run("xxxyy");
  ASSERT_TRUE(r.has_value());
  EXPECT_THAT(r->value, "xxx");
  EXPECT_EQ(r->rest, "yy");
}

TEST(TakeWhileTest, SucceedsWithZeroMatches) {
  auto r = TakeWhile([](char c) { return c == 'x'; }).run("zzzyy");
  ASSERT_TRUE(r.has_value());
  EXPECT_THAT(r->value, "");
  EXPECT_EQ(r->rest, "zzzyy");
}

// TakeWhile1

TEST(TakeWhile1Test, CollectsRepeatedMatches) {
  auto r = TakeWhile1([](char c) { return c == 'x'; }).run("xxxyy");
  ASSERT_TRUE(r.has_value());
  EXPECT_THAT(r->value, "xxx");
  EXPECT_EQ(r->rest, "yy");
}

TEST(TakeWhile1Test, SucceedsWithZeroMatches) {
  auto r = TakeWhile1([](char c) { return c == 'x'; }).run("zzzyy");
  EXPECT_FALSE(r.has_value());
}

// ParseAll

TEST(ParseAllTest, ReturnsValueWhenAllInputConsumed) {
  EXPECT_THAT(ParseAll(Many(Digit()), "42"), IsOkAndHolds(ElementsAre(4, 2)));
}

TEST(ParseAllTest, ErrorsOnLeftoverInput) {
  EXPECT_THAT(ParseAll(Digit(), "4x"), StatusIs(absl::StatusCode::kInvalidArgument));
}

TEST(ParseAllTest, ErrorsOnParseFailure) {
  EXPECT_THAT(ParseAll(Digit(), "x"), StatusIs(absl::StatusCode::kInvalidArgument));
}

// Seq

TEST(SeqTest, ReturnsTuples) {
  auto p = Seq(Char('x'), Digit(), Char('y'));
  auto r = p.run("x1yk");
  ASSERT_TRUE(r.has_value());
  EXPECT_THAT(r->value, tuple('x', 1, 'y'));
  EXPECT_THAT(r->rest, "k");
}

// >>

TEST(OperatorBeforeTest, ReturnsOnlyB) {
  auto p = Digit() >> Char('x');
  auto r = p.run("1xy");
  ASSERT_TRUE(r.has_value());
  EXPECT_THAT(r->value, 'x');
  EXPECT_THAT(r->rest, "y");
}

// <<

TEST(OperatorAfterTest, ReturnsOnlyB) {
  auto p = Digit() << Char('x');
  auto r = p.run("1xy");
  ASSERT_TRUE(r.has_value());
  EXPECT_THAT(r->value, 1);
  EXPECT_THAT(r->rest, "y");
}

}  // namespace
}  // namespace core::parser
