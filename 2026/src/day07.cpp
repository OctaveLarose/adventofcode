#include "z3++.h"

#include <assert.h>
#include <flat_set>
#include <fstream>
#include <iostream>
#include <ranges>
#include <sstream>

#define DEBUG_ON true
#define DEBUG(str)                                                                                                     \
  if (DEBUG_ON)                                                                                                        \
    std::cerr << str << std::endl;

struct Coords {
  int x, y;
};

struct From {
  Coords offset;
  std::string ref;
};

struct Between {
  std::string a, b;
};

using Instruction = std::variant<From, Between>;

Coords get_coords_of(const std::string &s, std::unordered_map<std::string, Instruction> &rules,
                     std::unordered_map<std::string, Coords> &known_positions) {
  if (const auto it = known_positions.find(s); it != known_positions.end()) {
    return it->second;
  }

  const auto& rule = rules.at(s);
  Coords s_coords{};
  if (const auto* between = std::get_if<Between>(&rule)) {
    Coords a_coords = get_coords_of(between->a, rules, known_positions);
    Coords b_coords = get_coords_of(between->b, rules, known_positions);
    s_coords = Coords{.x = (a_coords.x + b_coords.x) / 2, .y = (a_coords.y + b_coords.y) / 2};
  } else if (const auto* from = std::get_if<From>(&rule)) {
    Coords ref_coords = get_coords_of(from->ref, rules, known_positions);
    s_coords = Coords{.x = (ref_coords.x + from->offset.x), .y = (ref_coords.y + from->offset.y)};
  }

  return known_positions[s] = s_coords;
}

int main() {
  std::ifstream file("inputs/input07");

  std::unordered_map<std::string, Instruction> rules;
  std::unordered_map<std::string, Coords> known_positions{};

  z3::context ctx;
  z3::solver solver(ctx);

  auto split = [](const std::string &s) -> std::vector<std::string> {
    std::vector<std::string> out;
    std::istringstream in(s);
    for (std::string w; in >> w;)
      out.push_back(w);
    return out;
  };

  auto parseCoords = [](const std::string &s) {
    Coords p{};
    sscanf(s.c_str(), "%d,%d", &p.x, &p.y);
    return p;
  };

  auto coords_to_z3 = [](z3::context &ctx, const std::string &name) -> std::pair<z3::expr, z3::expr> {
    auto target_x = ctx.real_const((name + "_x").c_str());
    auto target_y = ctx.real_const((name + "_y").c_str());
    return {target_x, target_y};
  };

  for (std::string line; std::getline(file, line);) {
    auto w = split(line);
    const std::string &name = w[0];
    if (w[2][0] == 'a') {
      auto point = parseCoords(w[3]);
      known_positions[name] = point;
      // ---
      auto [target_x, target_y] = coords_to_z3(ctx, name);
      solver.add(target_x == ctx.int_val(point.x));
      solver.add(target_y == ctx.int_val(point.y));
    } else if (w[2][0] == 'b') {
      rules[name] = Between{(w[3]), w[5]};
      // ---
      auto [target_x, target_y] = coords_to_z3(ctx, name);
      auto [a_x, a_y] = coords_to_z3(ctx, w[3]);
      auto [b_x, b_y] = coords_to_z3(ctx, w[5]);
      solver.add(2 * target_x == (a_x + b_x));
      solver.add(2 * target_y == (a_y + b_y));
    } else {
      Coords p = parseCoords(w[2]);
      rules[name] = From{.offset = p, .ref = w[4]};
      // ---
      auto [target_x, target_y] = coords_to_z3(ctx, name);
      auto [a_x, a_y] = coords_to_z3(ctx, w[4]);
      solver.add(target_x == (a_x + p.x));
      solver.add(target_y == (a_y + p.y));
    }
  }

  // we could also just use Z3, OFC. But when doing part 1, it wasn't clear yet that I'd need to use Z3
  auto [x, y] = get_coords_of("SHOVEL", rules, known_positions);
  std::cout << "Q1: " << x << "," << y << std::endl;

  // --------

  assert(solver.check() == z3::sat);
  z3::model m = solver.get_model();

  auto [target_x, target_y] = coords_to_z3(ctx, "X");
  std::cout << "Q2: " << m.eval(target_x).get_numeral_int() << "," << m.eval(target_y).get_numeral_int() << "\n";

  return 0;
}