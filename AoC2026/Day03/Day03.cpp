#include <vector>
#include <algorithm>

#include "Day03.h"

namespace AoC2026 {
    void Day03::Parse() {
        input = {};
        for (int y = 0; y < rawData.size(); y++) {
            for (int x = 0; x < rawData[y].size(); x++) {
                if (rawData[y][x] != '#') { continue; }
                if (!input.contains(y)) { input[y] = {}; }
                input[y].insert(x);
            }
        }
    }

    AoC::DayResult::PuzzleResult Day03::A() {
        int res = 0;
        for (const auto& [y0, row0] : input) {
            for (const auto& [y1, row1] : input) {
                if (y0 >= y1) { continue; }
                auto dim = y1 - y0;

                for (const auto& x0 : row0) {
                    auto x1 = x0 + dim;

                    if (!row0.contains(x1)) { continue; }
                    if (!row1.contains(x0)) { continue; }
                    if (!row1.contains(x1)) { continue; }
                    res++;
                }
            }
        }
        return res;
    }

    AoC::DayResult::PuzzleResult Day03::B() {
        int res = 0;
        for (const auto& [y0, row0] : input) {
            for (const auto& x0 : row0) {
                for (const auto& [y1, row1] : input) {
                    if (y1 <= y0) { continue; }
                    
                    for (const auto& x1 : row1) {
                        if (x1 < x0) { continue; }

                        if (y0 == y1 && x0 == x1) { continue; }
                        auto dx = x1 - x0;
                        auto dy = y1 - y0;

                        if (input.contains(y0 - dx) && input[y0 - dx].contains(x0 + dy)) {
                            if (input.contains(y1 - dx) && input[y1 - dx].contains(x1 + dy)) {
                                res++;
                            }
                        }
                    }
                }
            }
        }
        return res;
    }
}