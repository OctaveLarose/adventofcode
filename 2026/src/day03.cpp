#include <algorithm>
#include <flat_set>
#include <fstream>
#include <iostream>
#include <map>
#include <ranges>
#include <unordered_map>

#define DEBUG_ON true
#define DEBUG(str)                                                                                                     \
  if (DEBUG_ON)                                                                                                        \
    std::cerr << str << std::endl;

int main() {
  std::ifstream file("../inputs/input03");

  std::unordered_map<size_t, std::flat_set<size_t>> y_to_x{};

  int map_height;
  int map_width;

  int line_idx = 0;
  for (std::string line; std::getline(file, line);) {
    map_width = line.size();
    for (auto [char_idx, item] : std::views::enumerate(line)) {
      if (item == '#') {
        y_to_x[line_idx].insert(char_idx);
      }
    }
    line_idx++;
  }
  map_height = line_idx;

  int nbr_squares = 0;
  for (auto& [y, x_set]: y_to_x) {
    for (auto &x : x_set) {
      // NB: probably better to iterate over pairs of elements in the set?.. or have a x_to_y map
      for (size_t i = x + 1; i < map_width; i++) {
        if (!x_set.contains(i)) {
          continue;
        }

        int len = i - x;

        auto y_map_at_len_it = y_to_x.find(y + len);
        if (y_map_at_len_it == y_to_x.end()) {
          continue;
        }
        auto y_map_at_len = y_map_at_len_it->second;
        if (y_map_at_len.contains(x) && y_map_at_len.contains(i)) {
          DEBUG(std::format("({}, {}) ({}, {}) ({}, {}) ({}, {})", x, y, x + len, y, x, y + len, x + len, y + len));
          nbr_squares++;
        }
      }
    }
  }

  std::cout << "Q1: " << nbr_squares << std::endl;
  return 0;
}