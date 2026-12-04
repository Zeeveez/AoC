#include "Day04.h"
#include <iostream>
#include <utility>

namespace AoC2026 {
    Day04::BarCode::BarCode(std::string base) {
        this->base = base;
    }
    void Day04::BarCode::Extend(const Day04::BarCode& other) {
        this->base += other.base;
    }
    int Day04::BarCode::MinInstructions() {
        for (int len = 1; len < base.length(); len++) {
            for (int i = 0; i < base.length(); i++) {
                if (base[i] == '?') { continue; }

                for (int j = i % len; j < base.length(); j += len) {
                    if (base[j] != '?' and base[j] != base[i]) {
                        goto next_length;
                    }
                }
            }

            return len;
        next_length:
        }
        std::unreachable();
        return 0;
    }

    void Day04::Parse() {
        barcodes = {};
        for (auto& barcode : rawData) {
            barcodes.push_back(BarCode(barcode));
        }
    }

    AoC::DayResult::PuzzleResult Day04::A() {
        int res = 0;
        for (auto& barcode : barcodes) {
            res += barcode.MinInstructions();
        }
        return res;
    }

    AoC::DayResult::PuzzleResult Day04::B() {
        auto fullBarCode = BarCode("");
        for (auto& barcode : barcodes) {
            fullBarCode.Extend(barcode);
        }
        return fullBarCode.MinInstructions();
    }
}