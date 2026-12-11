#include "Day11.h"
#include <sstream>
#include <ranges>
#include <algorithm>

namespace AoC2026 {
    Day11::Instruction::Instruction(std::string instruction) {
        std::vector<std::string> segments = {};
        std::stringstream ss(instruction);
        std::string segment;
        while (std::getline(ss, segment, ' '))
        {
            segments.push_back(segment);
        }

        operation = segments[3][0];
        operand = std::stoll(segments[3][0] == '+' ? segments[4] : segments[2]);
        condition = segments.size() > 5 ? segments[7][0] : '.';
        conditionValue = std::stoll(segments.size() > 5 ? segments[8] : "0");
    }

    bool Day11::Instruction::MeetsCondition(std::int64_t value) {
        return condition == '.'
            || condition == '>' && value > conditionValue
            || condition == '<' && value < conditionValue;
    }

    std::int64_t Day11::Instruction::Apply(std::int64_t value) {
        if (!MeetsCondition(value)) { return value; }
        return operation == '+' ? operand + value : operand - value;
    }

    std::int64_t Day11::Instruction::Reverse(std::int64_t value) {
        return operation == '+' ? value - operand : operand - value;
    }

    Day11::Range Day11::Instruction::Reverse(Day11::Range range) {
        range = Range(Reverse(range.min), Reverse(range.max));
        range.Sort();
        return range;
    }

    void Day11::Instruction::AddReverses(std::vector<Day11::Range>& reverses, Day11::Range range) {
        if (condition == '.') { reverses.push_back(Reverse(range)); return; }

        auto remainder = Reverse(range);
        if (condition == '<') {
            auto dontMeetConditionAfter = Range(std::max(range.min, conditionValue), range.max);
            auto meetConditionBefore = Range(remainder.min, std::min(remainder.max, conditionValue - 1));
            if (dontMeetConditionAfter.max >= dontMeetConditionAfter.min) { reverses.push_back(dontMeetConditionAfter); }
            if (meetConditionBefore.max >= meetConditionBefore.min) { reverses.push_back(meetConditionBefore); }
        }
        else if (condition == '>') {
            auto dontMeetConditionAfter = Range(range.min, std::min(range.max, conditionValue));
            auto meetConditionBefore = Range(std::max(remainder.min, conditionValue + 1), remainder.max);
            if (dontMeetConditionAfter.max >= dontMeetConditionAfter.min) { reverses.push_back(dontMeetConditionAfter); }
            if (meetConditionBefore.max >= meetConditionBefore.min) { reverses.push_back(meetConditionBefore); }
        }
    }

    void Day11::Parse() {
        instructions = {};
        for (auto& line : rawData) {
            instructions.push_back(Instruction(line));
        }
    }

    std::vector<Day11::Range> Day11::Merge(std::vector<Day11::Range>& ranges) {
        for (auto& range : ranges) { range.Sort(); }
        std::sort(ranges.begin(), ranges.end(), [](auto& r1, auto& r2) { return r1.min < r2.min; });
        std::vector<Day11::Range> newRanges = { ranges[0] };
        for (std::size_t i = 1; i < ranges.size(); i++) {
            if (newRanges.back().max >= ranges[i].min - 1) {
                newRanges.back().max = std::max(newRanges.back().max, ranges[i].max);
            }
            else {
                newRanges.push_back(ranges[i]);
            }
        }
        return newRanges;
    }

    AoC::DayResult::PuzzleResult Day11::A() {
        std::int64_t res = 2026;
        for (auto& instruction : instructions) {
            res = instruction.Apply(res);
        }
        return res;
    }

    AoC::DayResult::PuzzleResult Day11::B() {
        std::vector<Range> ranges = { Range(2026, 2026) };
        int i = 0;
        for (auto& instruction : std::views::reverse(instructions)) {
            std::vector<Range> newRanges = {};
            for (auto& range : ranges) {
                instruction.AddReverses(newRanges, range);
            }
            ranges = Merge(newRanges);
            //for (auto& range : ranges) {
            //    std::cout << range.min << '-' << range.max << ", ";
            //    //for (int i = range.min; i <= range.max; i++) {
            //    //    std::cout << i << ", ";
            //    //}
            //}
            //std::cout << "\n";
        }
        std::uint64_t res = 0;
        for (auto& range : ranges) {
            res += range.max - range.min + 1;
        }
        return res;
    }
}