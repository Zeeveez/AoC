#pragma once
#include <vector>
#include <string>
#include "../../Shared/Day/Day.h"

namespace AoC2026 {
    class Day04 : public AoC::Day<std::vector<std::string>, 2026, 4> {
    private:
        int Solve(const std::string& base);

        AoC::DayResult::PuzzleResult A() override;
        AoC::DayResult::PuzzleResult B() override;
    };
}