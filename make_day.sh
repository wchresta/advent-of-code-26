#!/usr/bin/env bash

set -uo pipefail

day="$1"
if [ -z "${day}" ]; then
    echo >2 "Usage: $0 00"
    exit 1;
fi

cat ./tmpl/day00_main.cpp.tmpl | sed "s/day00/day${day}/g" > ./src/day${day}_main.cpp
cat ./tmpl/day00_test.cpp.tmpl | sed "s/\([Dd]\)ay00/\1ay${day}/g" > ./src/day${day}_test.cpp
cat ./tmpl/day00.cpp.tmpl | sed "s/day00/day${day}/g" > ./src/day${day}.cpp
cat ./tmpl/day00.h.tmpl | sed "s/day00/day${day}/g" > ./src/day${day}.h

echo "make_day(day${day})" >> ./CMakeLists.txt
