#pragma once
#include <vector>
#include <string>
#include "../../Shared/Day/Day.h"

namespace AoC2026 {
    class Day01 : public AoC::Day<std::vector<std::uint64_t>, 2026, 1> {
    private:
        AoC::DayResult::PuzzleResult A() override;
        AoC::DayResult::PuzzleResult B() override;
    };
}