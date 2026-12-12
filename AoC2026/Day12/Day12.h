#pragma once
#include <vector>
#include <string>
#include <unordered_map>
#include <map>
#include <tuple>
#include "../../Shared/Day/Day.h"

namespace AoC2026 {
    class Day12 : public AoC::Day<std::vector<std::string>, 2026, 12> {
    private:
        enum {
            TOP = 0b0001,
            BOTTOM = 0b0010,
            LEFT = 0b0100,
            RIGHT = 0b1000
        };
        std::vector<int> dirPairs = {
            TOP | BOTTOM,
            TOP | LEFT,
            TOP | RIGHT,
            BOTTOM | LEFT,
            BOTTOM | RIGHT,
            LEFT | RIGHT
        };

        std::unordered_map<char, std::vector<std::string>> recursiveMaps = {};
        std::unordered_map<char, std::vector<std::string>> mundaneMaps = {};

        std::map<std::tuple<char, int>, std::unordered_map<int, std::int64_t>> costCache = {};

        void Parse() override;

        void MundaneMapCost(std::vector<std::string>& map, char id, int dir);

        std::int64_t Cost(char mapId, int depth, int fromDir = LEFT, int toDir = RIGHT);

        AoC::DayResult::PuzzleResult A() override;
        AoC::DayResult::PuzzleResult B() override;
    };
}