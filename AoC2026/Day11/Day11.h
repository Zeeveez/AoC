#pragma once
#include <vector>
#include <string>
#include <cstdint>
#include <cmath>
#include "../../Shared/Day/Day.h"

namespace AoC2026 {
    class Day11 : public AoC::Day<std::vector<std::string>, 2026, 11> {
    private:
        class Range {
        public:
            std::int64_t min;
            std::int64_t max;
            Range(std::int64_t a, std::int64_t b) : min(a), max(b) {}
            void Sort() { if (max < min) { std::swap(min, max); } }
        };

        class Instruction {
        public:
            char operation;
            std::int64_t operand;
            char condition;
            std::int64_t conditionValue;

            Instruction(std::string instruction);
            bool MeetsCondition(std::int64_t value);
            std::int64_t Apply(std::int64_t value);
            std::int64_t Reverse(std::int64_t value);
            Range Reverse(Range range);
            void AddReverses(std::vector<Range>& reverses, Range range);
        };

        std::vector<Instruction> instructions = {};

        void Parse() override;
        std::vector<Range> Merge(std::vector<Range>& ranges);

        AoC::DayResult::PuzzleResult A() override;
        AoC::DayResult::PuzzleResult B() override;
    };
}