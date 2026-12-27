#include "day06.h"

#include <absl/status/statusor.h>
#include <absl/strings/str_format.h>
#include <absl/strings/str_join.h>
#include <absl/strings/string_view.h>

#include <queue>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "core.h"
#include "parser.h"

namespace day06 {
using absl::StatusOr;
using absl::StrFormat;
using absl::string_view;
using absl::StrJoin;
using core::parser::Char;
using core::parser::Int;
using core::parser::Lines;
using core::parser::ParseAll;
using core::parser::Parser;
using core::parser::Reply;
using core::parser::Seq;
using std::queue;
using std::string;
using std::unordered_map;
using std::unordered_set;
using std::vector;

Pos operator+(Pos a, Pos b) { return Pos(a.x + b.x, a.y + b.y); }
Pos operator-(Pos a, Pos b) { return Pos(a.x - b.x, a.y - b.y); }

string SolveDay() {
  unordered_map<int, Pos> pos;
  pos[1] = Pos(47, 30);
  pos[2] = Pos(29, 59);
  pos[3] = Pos(56, 35);

  auto part1 = core::SolveFile("day06", Solve1);
  auto part2 = core::SolveFile("day06", [&](string_view s) { return Solve2(pos, 2026, s); });
  return StrFormat("%s\n%s", part1, part2);
}

struct Light {
  int node;
  vector<int> edges;
};

Parser<Light> ParseLight() {
  return Seq(Int(), Char('-') >> SepBy1(Int(), Char(','))).Map([](auto t) -> Light {
    return std::make_from_tuple<Light>(move(t));
  });
}

using Input = vector<Light>;

StatusOr<Input> ParseInput(string_view s) { return ParseAll(Lines(ParseLight()), s); }

unordered_map<int, vector<int>> FindEdgeMap(Input input) {
  unordered_map<int, vector<int>> edges;
  for (auto& light : input) {
    if (!edges.contains(light.node)) edges[light.node] = {};
    for (auto e : light.edges) {
      if (!edges.contains(e)) edges[e] = {};
      edges[e].push_back(light.node);
      edges[light.node].push_back(e);
    }
  }

  return edges;
}

StatusOr<string> PSolve1(Input input) {
  auto edges = FindEdgeMap(input);

  // We have all edges in edges now. Let's find the corners
  queue<int> queue;
  unordered_set<int> seen;
  for (auto it : edges) {
    if (it.second.size() == 2) {
      queue.push(it.first);
      seen.insert(it.first);
    }
  }

  // Perform a breadth first search; the last visited node is our center.
  int last_seen = 0;
  while (!queue.empty()) {
    auto curr = queue.front();
    queue.pop();

    for (auto other : edges.at(curr)) {
      if (seen.insert(other).second) queue.push(other);
    }

    last_seen = curr;
  }

  return StrFormat("%d", last_seen);
}

StatusOr<string> Solve1(string_view input) { return core::ParseSolve(input, ParseInput, PSolve1); }

StatusOr<string> PSolve2(PosMap pos, int want, Input input) {
  auto edges = FindEdgeMap(input);

  // Find any corner; we'll make this (0,0) and it's buddies (1,0) and (0,1) arbitrarily.
  int base_corner;
  for (auto it : edges) {
    if (it.second.size() != 2) continue;
    base_corner = it.first;
    break;
  }

  PosMap base_pos = {
      {base_corner, {0, 0}},
      {edges[base_corner][0], {1, 0}},
      {edges[base_corner][1], {0, 1}},
  };

  unordered_set<int> seen;
  seen.insert(base_corner);
  seen.insert(edges[base_corner][0]);
  seen.insert(edges[base_corner][1]);

  // We fill the queue will all neighbours of our new base vectors;
  queue<int> queue;
  for (auto n : edges[edges[base_corner][0]]) {
    if (!seen.contains(n)) {
      queue.push(n);
      seen.insert(n);
    }
  }
  for (auto n : edges[edges[base_corner][1]]) {
    if (!seen.contains(n)) {
      queue.push(n);
      seen.insert(n);
    }
  }

  // bfs, assigning all positions. Every element in the queue is guaranteed to have two neighbours
  // that have positions. Also, positions always increase.
  while (!queue.empty()) {
    int curr = queue.front();
    queue.pop();

    // By construction, there should always be exactly two neigbours that we have seen before.
    vector<Pos> npos;
    for (auto next : edges[curr]) {
      if (seen.insert(next).second) queue.push(next);
      if (base_pos.contains(next)) npos.push_back(base_pos[next]);
    }

    if (npos.size() == 2) {
      // We are in the middle; where we have two known neighbours.
      // The max of both coordinates is our coordinate.
      base_pos[curr] = Pos(std::max(npos[0].x, npos[1].x), std::max(npos[0].y, npos[1].y));
    } else if (npos.size() == 1) {
      // We are at the edge, where one of the coordinates must be 0.
      if (npos[0].x == 0) {
        base_pos[curr] = Pos(0, npos[0].y + 1);
      } else {
        base_pos[curr] = Pos(npos[0].x + 1, 0);
      }
    } else {
      return absl::InvalidArgumentError(
          "Found an invalid state where bfs found a node with neither 1 or 2 known neighbours");
    }
  }

  // Now all lights have base coordinates.
  // Let's figure out how long our vectors are.
  auto v1_id = pos.begin()->first;
  auto v1_pos = pos.begin()->second;
  auto v1_base_pos = base_pos[v1_id];

  auto v2_id = std::next(pos.begin())->first;
  auto v2_pos = std::next(pos.begin())->second;
  auto v2_base_pos = base_pos[v2_id];

  auto v_diff = v2_pos - v1_pos;
  auto v_base_diff = v2_base_pos - v1_base_pos;
  // We want to know what (1,0) and (0,1) are in our pos space
  Pos base = Pos(v_diff.x / v_base_diff.x, v_diff.y / v_base_diff.y);

  // The base coordinate of our target light.
  Pos want_base_pos = base_pos[want];
  // The known difference v1 -> want in base space.
  Pos want_base_diff = want_base_pos - v1_base_pos;
  // Let's map this diff to the real space.
  Pos want_diff = Pos(want_base_diff.x * base.x, want_base_diff.y * base.y);
  // And now we know how to get to want from v1.
  Pos want_pos = v1_pos + want_diff;

  return StrFormat("%v", want_pos);
}

StatusOr<string> Solve2(const PosMap& pos, int want, string_view input) {
  return core::ParseSolve(input, ParseInput,
                          [&](Input input) { return PSolve2(pos, want, input); });
}

}  // namespace day06
