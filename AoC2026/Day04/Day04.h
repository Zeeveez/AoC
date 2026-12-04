#pragma once
#include <vector>
#include <string>
#include "../../Shared/Day/Day.h"

namespace AoC2026 {
    class Day04 : public AoC::Day<std::vector<std::string>, 2026, 4> {
    private:
        class BarCode {
        private:
            std::string base;

        public:
            BarCode(std::string base);
            void Extend(const BarCode& other);
            int MinInstructions();
        };

        std::vector<BarCode> barcodes = {};

        void Parse() override;

        AoC::DayResult::PuzzleResult A() override;
        AoC::DayResult::PuzzleResult B() override;
    };
}