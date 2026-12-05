#pragma once
#include <vector>
#include <string>
#include <limits>
#include "../../Shared/Day/Day.h"

namespace AoC2026 {
    class Day05 : public AoC::Day<std::vector<std::string>, 2026, 5> {
    private:
        class Button {
        private:
            enum class ButtonAction {
                ADD,
                MULTIPLY,
                DIVIDE,
                REPLACE,
                OCTAL,
                BACKSPACE
            };

            ButtonAction action = ButtonAction::ADD;
            int opA = 0;
            int opB = 0;

        public:
            Button(std::string src);

            int Press(int input);
        };

        std::vector<Button> buttons = {};

        void Parse() override;

        int Solve(int maxIterations = std::numeric_limits<int>::max());

        AoC::DayResult::PuzzleResult A() override;
        AoC::DayResult::PuzzleResult B() override;
    };
}