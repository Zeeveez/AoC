#pragma once
#include <vector>
#include <string>
#include <cstdint>
#include "../../Shared/Day/Day.h"

namespace AoC2026 {
    class Day10 : public AoC::Day<std::vector<std::string>, 2026, 10> {
    private:
        std::vector<std::vector<std::pair<int, int>>> bots;

        void Parse() override;

        inline int PosToIdx(int x, int y) { return y * 100 + x; }
        inline std::pair<int, int> IdxToPos(int idx) { return { idx % 100, idx / 100 }; }

        std::uint64_t GetMinPathLength(std::size_t region, std::size_t botId);
        std::uint64_t GetMinPathLength(std::size_t region);

        AoC::DayResult::PuzzleResult A() override;
        AoC::DayResult::PuzzleResult B() override;
    };
}