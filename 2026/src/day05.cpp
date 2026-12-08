#include "../../../../../../../usr/include/c++/16/regex"

#include <flat_set>
#include <fstream>
#include <iostream>
#include <limits.h>
#include <numeric>
#include <queue>
#include <ranges>
#include <set>

#define DEBUG_ON true
#define DEBUG(str)                                                                                                     \
  if (DEBUG_ON)                                                                                                        \
    std::cerr << str << std::endl;

#define MAX_VALUE 9999

class Button {
public:
  virtual ~Button() = default;
  [[nodiscard]] virtual int visit(int input) const = 0;
};

class Append : public Button {
  int n_;

public:
  explicit Append(const int n) : n_(n) {};

  [[nodiscard]] int visit(const int input) const override {
    if (input == 0) {
      return n_;
    }
    int ret = input * 10 + n_;
    return (ret > MAX_VALUE) ? input : ret;
  }
};

class Multiply : public Button {
  int n_;

public:
  explicit Multiply(int n) : n_(n) {};

  [[nodiscard]] int visit(const int input) const override {
    int ret = input * n_;
    return (ret > MAX_VALUE) ? input : ret;
  }
};

class Divide : public Button {
  int n_;

public:
  explicit Divide(int n) : n_(n) {};

  [[nodiscard]] int visit(const int input) const override { return input / n_; }
};

class Replace : public Button {
  int a_;
  int b_;

public:
  explicit Replace(const int a, const int b) : a_(a), b_(b) {};

  [[nodiscard]] int visit(int input) const override {
    if (input == 0 && a_ == 0) {
      return b_;
    }

    int multiplier = 1;
    int total = 0;
    while (input > 0) {
      const int digit = input % 10;
      const int new_digit = (digit == a_) ? b_ : digit;

      input /= 10;
      total += new_digit * multiplier;
      multiplier *= 10;
    }

    return total;
  }
};

class Oct : public Button {
public:
  explicit Oct() = default;

  [[nodiscard]] int visit(int input) const override {
    int ret = 0;
    int multiplier = 1;

    while (input > 0) {
      ret += (input % 8) * multiplier;
      input /= 8;
      multiplier *= 10;
    }
    return (ret > MAX_VALUE) ? input : ret;
  }
};

class Bksp : public Button {
public:
  explicit Bksp() = default;

  [[nodiscard]] int visit(const int input) const override { return input / 10; }
};

int get_sum_nbrs_reachable(std::vector<std::unique_ptr<Button>>& buttons, int max_button_presses) {
  std::set<int> numbers;
  std::queue<int> q1{};
  q1.push(0);

  int depth = 0;

  while (!q1.empty() && depth < max_button_presses) {
    int q1_size = q1.size();
    for (int i = 0; i < q1_size; ++i) {
      const int val = q1.front();
      q1.pop();
      for (auto& b: buttons) {
        int new_val = b->visit(val);
        if (!numbers.contains(new_val)) {
          numbers.insert(new_val);
          q1.push(new_val);
        }
      }
    }
    depth++;
  }

  return std::accumulate(numbers.begin(), numbers.end(), 0);
}

int main() {
  std::ifstream file("inputs/input05");
  std::string input;
  std::getline(file, input);

  std::vector<std::unique_ptr<Button>> buttons;

  std::regex pattern(R"(\[([^\]]+)\])");
  auto begin = std::sregex_iterator(input.begin(), input.end(), pattern);
  for (auto it = begin; it != std::sregex_iterator(); ++it) {
    std::string button = (*it)[1].str();
    if (button.size() == 1) {
      buttons.emplace_back(std::make_unique<Append>(button[0] - '0'));
    } else if (button[0] == '*') {
      buttons.emplace_back(std::make_unique<Multiply>(std::stoi(button.substr(1))));
    } else if (button[0] == '/') {
      buttons.emplace_back(std::make_unique<Divide>(std::stoi(button.substr(1))));
    } else if (button[0] == 'o') {
      buttons.emplace_back(std::make_unique<Oct>());
    } else if (button[0] == 'b') {
      buttons.emplace_back(std::make_unique<Bksp>());
    } else if (button[2] == '>') {
      buttons.emplace_back(std::make_unique<Replace>(button[0] - '0', button[3] - '0'));
    } else {
      std::unreachable();
    }
  }

  std::cout << "Q1: " << get_sum_nbrs_reachable(buttons, 3) << std::endl;
  std::cout << "Q2: " << get_sum_nbrs_reachable(buttons, INT_MAX) << std::endl;

  return 0;
}