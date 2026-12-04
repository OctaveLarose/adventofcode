//
// Created by octavel on 12/1/26.
//

#include <algorithm>
#include <fstream>
#include <iostream>
#include <unordered_map>

#define DEBUG_ON false
#define DEBUG(str)                                                                                                     \
  if (DEBUG_ON)                                                                                                        \
    std::cerr << str << std::endl;

constexpr int NUM_COLORS = 6;
// NB: in a real codebase this would ofc be `enum class` but here the naive conversion to int is convenient
enum Color { RED = 0, ORANGE = 1, YELLOW = 2, GREEN = 3, BLUE = 4, VIOLET = 5 };

static Color &operator--(Color &color) {
  // NB: in theory we'd make it wrap around 0/RED, but for this problem it's fine as is
  color = static_cast<Color>(static_cast<unsigned>(color) - 1);
  return color;
}

int q1(const std::string &program, std::unordered_map<char, Color> colors_map) {
  Color cur_color = Color::RED;
  int distance = 0;

  for (char c : program) {
    const Color next = colors_map[c];
    if (next == cur_color) {
      distance += NUM_COLORS;
    } else if (next > cur_color) {
      distance += (next - cur_color);
    } else {
      distance += NUM_COLORS;
      distance += (next - cur_color);
    }
    cur_color = next;
    // DEBUG(distance);
  }

  std::cout << "Q1: " << distance << std::endl;

  return 0;
}

int q2(const std::string &program, std::unordered_map<char, Color> colors_map) {
  std::unordered_map<Color, int> tallied_colors{}; // NB: int[NUM_COLORS] would have also worked tbh
  for (char c : program) {
    tallied_colors[colors_map[c]]++;
  }

  int max_distance = tallied_colors[Color::RED] * 6;

  // NB: would have been better to make this a `Color` and overload `-` for later operation to wrap for us
  // Might also let us avoid the red special case above
  // But hey, this works fine and it's just advent of code
  int last_color = 6;

  for (Color cur_color = Color::VIOLET; cur_color > Color::RED; --cur_color) {
    if (!tallied_colors.contains(cur_color)) {
      continue;
    }
    const int distance_from_prev_color = NUM_COLORS - (last_color - cur_color);
    DEBUG(distance_from_prev_color);
    max_distance += distance_from_prev_color + (tallied_colors[cur_color] - 1) * NUM_COLORS;
    last_color = cur_color;
  }

  std::cout << "Q2: " << max_distance << std::endl;

  return 0;
}

int main() {
  std::ifstream file("../inputs/input02");
  std::string program;
  std::getline(file, program);
  DEBUG(program);

  std::unordered_map<char, Color> colors_map{{'r', Color::RED},   {'o', Color::ORANGE}, {'y', Color::YELLOW},
                                             {'g', Color::GREEN}, {'b', Color::BLUE},   {'v', Color::VIOLET}};

  q1(program, colors_map);
  q2(program, colors_map);
}