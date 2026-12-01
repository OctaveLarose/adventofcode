//
// Created by octavel on 12/1/26.
//

#include <algorithm>
#include <fstream>
#include <iostream>
#include <queue>
#include <unordered_map>

#define DEBUG_ON true
#define DEBUG(str) if (DEBUG_ON) std::cerr << str << std::endl;

int main()
{
    std::unordered_map<int, int> map;
    std::ifstream file("../inputs/input01");

    for (std::string line; std::getline(file, line); ) {
        map[std::stoi(line)]++;
    }

    std::vector<std::pair<int, int>> sorted_nums;

    for (const auto& [fst, snd]: map) {
        sorted_nums.emplace_back(fst, snd);
    }

    std::ranges::sort(sorted_nums.begin(), sorted_nums.end(), [](auto p1, auto p2) {return p2.second < p1.second;});

    std::cout << "Q1: " << sorted_nums[0].first * sorted_nums[1].first * sorted_nums[2].first << std::endl;
    auto reversed_sorted_nums = sorted_nums.rbegin();
    std::cout << "Q2: " << reversed_sorted_nums[0].first * reversed_sorted_nums[1].first * reversed_sorted_nums[2].first << std::endl;

    return 0;
}
