cmake_minimum_required(VERSION 3.10)
project(aoc26 VERSION 0.1 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(GoogleTest)

add_library(core src/core.h src/core.cpp src/parser.h src/parser.cpp)
target_include_directories(core PUBLIC include)
target_compile_features(core PUBLIC cxx_std_20)

find_package(absl REQUIRED)
find_package(GTest REQUIRED)
enable_testing()

target_link_libraries(core PUBLIC
  absl::strings
  absl::flat_hash_map
  absl::log
  absl::status
  absl::statusor
  absl::status_macros
  absl::time
)

add_executable(parser_test src/parser_test.cpp)
target_link_libraries(parser_test PRIVATE core absl::status_matchers GTest::gtest_main GTest::gmock)
gtest_discover_tests(parser_test)

function(make_day day)
  add_library("${day}" "src/${day}.cpp" "src/${day}.h")
  target_link_libraries("${day}" PUBLIC core)
  target_compile_features("${day}" PUBLIC cxx_std_20)

  add_executable("${day}_main" "src/${day}_main.cpp")
  target_link_libraries("${day}_main" PRIVATE "${day}")

  add_executable("${day}_test" "src/${day}_test.cpp")
  target_link_libraries("${day}_test" PRIVATE "${day}")
  target_link_libraries("${day}_test" PRIVATE GTest::gtest_main)
  gtest_discover_tests("${day}_test")
endfunction()

make_day(day01)
make_day(day02)
make_day(day03)
make_day(day04)
make_day(day05)
make_day(day06)
make_day(day07)
make_day(day08)
