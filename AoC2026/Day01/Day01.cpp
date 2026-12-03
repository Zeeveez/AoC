#include <unordered_map>
#include <vector>
#include <algorithm>

#include "Day01.h"

namespace AoC2026 {
    AoC::DayResult::PuzzleResult Day01::A() {
        std::unordered_map<std::uint64_t, std::uint64_t> counts = {};
        for (auto& v : rawData) { ++counts[v]; }
        std::vector<std::pair<int, int>> countsArr = {};
        for (auto& kvp : counts) { countsArr.push_back(kvp); }
        std::sort(countsArr.begin(), countsArr.end(), [](auto& a, auto& b) { return a.second > b.second; });
        return countsArr[0].first * countsArr[1].first * countsArr[2].first;
    }

    AoC::DayResult::PuzzleResult Day01::B() {
        std::unordered_map<std::uint64_t, std::uint64_t> counts = {};
        for (auto& v : rawData) { ++counts[v]; }
        std::vector<std::pair<int, int>> countsArr = {};
        for (auto& kvp : counts) { countsArr.push_back(kvp); }
        std::sort(countsArr.begin(), countsArr.end(), [](auto& a, auto& b) { return a.second < b.second; });
        return countsArr[0].first * countsArr[1].first * countsArr[2].first;
    }
}