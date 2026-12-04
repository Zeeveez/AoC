#include "Day02.h"
#include <utility>
#include <algorithm>

namespace AoC2026 {
    void Day02::Parse() {
        instructions = {};
        for (auto& c : rawData) {
            // c => sort index * n + move cost
            switch (c) {
            case 'r':
                instructions.push_back(0); // 0 * 6 + 0
                break;
            case 'o':
                instructions.push_back(31); // 5 * 6 + 1
                break;
            case 'y':
                instructions.push_back(26); // 4 * 6 + 2
                break;
            case 'g':
                instructions.push_back(21); // 3 * 6 + 3
                break;
            case 'b':
                instructions.push_back(16); // 2 * 6 + 4
                break;
            case 'v':
                instructions.push_back(11); // 1 * 6 + 5
                break;
            default:
                std::unreachable();
            }
        }
    }

    AoC::DayResult::PuzzleResult Day02::A() {
        return Solve();
    }

    AoC::DayResult::PuzzleResult Day02::B() {
        return Solve(true);
    }

    int Day02::Solve(bool part2) {
        if (part2) {
            std::sort(instructions.begin(), instructions.end());
        }

        int res = 0;
        int pos = 0; // r
        for (auto& i : instructions) {
            auto dist = (i - pos) % 6;
            if (dist < 1) { dist += 6; }
            res += dist;
            pos = i;
        }

        return res;
    }
}