#pragma once
#include <vector>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include "../../Shared/Day/Day.h"

namespace AoC2026 {
    class Day03 : public AoC::Day<std::vector<std::string>, 2026, 3> {
    private:
        void Parse() override;
        AoC::DayResult::PuzzleResult A() override;
        AoC::DayResult::PuzzleResult B() override;

        std::unordered_map<int, std::unordered_set<int>> input;
    };
}