#include <algorithm>
#include <flat_set>
#include <fstream>
#include <iostream>
#include <limits.h>
#include <map>
#include <queue>
#include <ranges>
#include <unordered_map>

#define DEBUG_ON false
#define DEBUG(str)                                                                                                     \
  if (DEBUG_ON)                                                                                                        \
    std::cerr << str << std::endl;

enum Barcode { RED, ORANGE, YELLOW, GREEN, BLUE, VIOLET, WILDCARD };

template <typename T>
void printVector(const std::vector<T> &vec) {
  for (const auto &item : vec) {
    std::cout << item << " ";
  }
  std::cout << std::endl;
}

Barcode char_to_barcode(const char c) {
  switch (c) {
  case 'r':
    return Barcode::RED;
  case 'o':
    return Barcode::ORANGE;
  case 'y':
    return Barcode::YELLOW;
  case 'g':
    return Barcode::GREEN;
  case 'b':
    return Barcode::BLUE;
  case 'v':
    return Barcode::VIOLET;
  case '?':
    return Barcode::WILDCARD;
  default:
    std::cerr << "Parsing error" << std::endl;
    exit(42);
  }
}

bool check_if_valid_seq(const std::vector<Barcode> &seq, std::vector<Barcode> combination) {
  int i = 0;
  while (true) {
    for (Barcode& b : combination) {
      if (i == seq.size()) {
        return true;
      }
      if (b == Barcode::WILDCARD && seq[i] != Barcode::WILDCARD) {
        b = seq[i];
      } else if (seq[i] != Barcode::WILDCARD && b != seq[i]) {
        return false;
      }

      i++;
    }
  }
}

int get_num_instructions(const std::vector<Barcode> &seq) {
  std::vector<Barcode> combination{};

  for (int i = 0; i < seq.size(); i++) {
    combination.push_back(seq[i]);
    if (check_if_valid_seq(seq, combination)) { // NB: not passing by reference is intentional!
      return i + 1;
    }
  }
  std::unreachable();
}

int main() {
  std::ifstream file("inputs/input04");

  std::vector<std::vector<Barcode>> sequences;

  for (std::string line; std::getline(file, line);) {
    std::vector<Barcode> barcode_line;
    barcode_line.reserve(line.size());
    std::ranges::transform(line, std::back_inserter(barcode_line), char_to_barcode);
    sequences.push_back(barcode_line);
  }

  int seq_sum = 0;
  for (auto &seq : sequences) {
    int n = get_num_instructions(seq);
    DEBUG(n);
    seq_sum += n;
  }

  std::cout << "Q1: " << seq_sum << std::endl;

  // --------

  std::vector<Barcode> flat_sequence = {};
  for (Barcode b: sequences | std::views::join) {
    flat_sequence.push_back(b);
  }

  std::cout << "Q2: " << get_num_instructions(flat_sequence) << std::endl;

  return 0;
}