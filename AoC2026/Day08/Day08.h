#pragma once
#include <vector>
#include <string>
#include "../../Shared/Day/Day.h"

namespace AoC2026 {
    class Day08 : public AoC::Day<std::vector<std::string>, 2026, 8> {
    private:
        std::string seed;
        std::uint64_t start = 0;
        std::uint64_t length = 0;

        void Parse() override;

        char GetLetter(std::size_t position);

        AoC::DayResult::PuzzleResult A() override;
        AoC::DayResult::PuzzleResult B() override;
    };
}