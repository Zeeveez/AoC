#pragma once
#include <vector>
#include <string>
#include "../../Shared/Day/Day.h"

namespace AoC2026 {
    class Day02 : public AoC::Day<std::string, 2026, 2> {
    private:
        void Parse() override;
        AoC::DayResult::PuzzleResult A() override;
        AoC::DayResult::PuzzleResult B() override;

        int Solve(bool part2 = false);

        std::vector<int> instructions;
    };
}