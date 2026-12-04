#include "Day04.h"
#include <iostream>

namespace AoC2026 {
    int Day04::Solve(const std::string& base) {
        for (int len = 1; len < base.length(); len++) {
            for (int i = 0; i < len; i++) {
                char expected = base[i];
                for (int j = i; j < base.length(); j += len) {
                    if (expected == '?') { expected = base[j]; }
                    else if (base[j] != '?' and base[j] != expected) {
                        goto next_length;
                    }
                }
            }

            return len;
        next_length:
        }
        return base.length();
    }

    AoC::DayResult::PuzzleResult Day04::A() {
        int res = 0;
        for (auto& barcode : rawData) {
            res += Solve(barcode);
        }
        return res;
    }

    AoC::DayResult::PuzzleResult Day04::B() {
        std::string s = "";
        s.reserve(30000);
        for (auto& barcode : rawData) {
            s += barcode;
        }
        return Solve(s);
    }
}