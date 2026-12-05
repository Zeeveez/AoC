#include "Day05.h"
#include <string>
#include <algorithm>
#include <iomanip>
#include <sstream>
#include <utility>
#include <array>
#include <unordered_set>

namespace AoC2026 {
    Day05::Button::Button(std::string src) {
        // Assumes all numbers are single digit numbers
        if (src[1] == '*') {
            this->action = ButtonAction::MULTIPLY;
            this->opA = src[2] - '0';
        }
        else if (src[1] == '/') {
            this->action = ButtonAction::DIVIDE;
            this->opA = src[2] - '0';
        }
        else if (src[1] == 'o') {
            this->action = ButtonAction::OCTAL;
        }
        else if (src[1] == 'b') {
            this->action = ButtonAction::BACKSPACE;
        }
        else if (src[2] == '-') {
            this->action = ButtonAction::REPLACE;
            this->opA = src[1] - '0';
            this->opB = src[4] - '0';
        }
        else {
            this->action = ButtonAction::ADD;
            this->opA = src[1] - '0';
        }
    }

    int Day05::Button::Press(int input) {
        int res = input;
        switch (action) {
        case ButtonAction::ADD:
            res = input * 10 + opA;
            break;
        case ButtonAction::MULTIPLY:
            res = input * opA;
            break;
        case ButtonAction::DIVIDE:
            res = input / opA;
            break;
        case ButtonAction::REPLACE: {
            auto s = std::to_string(input);
            std::replace(s.begin(), s.end(), '0' + opA, '0' + opB);
            res = std::stoi(s);
            break;
        }
        case ButtonAction::OCTAL: {
            std::ostringstream s;
            s << std::oct << input;
            res = std::stoi(s.str());
            break;
        }
        case ButtonAction::BACKSPACE:
            res = input / 10;
            break;
        }
        return res < 10000 ? res : input;
    }

    void Day05::Parse() {
        buttons = {};
        std::stringstream allButtons(rawData[0]);
        std::string button;
        while (std::getline(allButtons, button, ' '))
        {
            buttons.push_back(Button(button));
        }
    }

    int Day05::Solve(int maxIterations) {
        std::array<bool, 10000> seenNumbers{};
        std::unordered_set<int> numbers = {};
        numbers.insert(0);

        for (int i = 0; i < maxIterations; i++) {
            std::unordered_set<int> newNumbers = {};
            for (auto& number : numbers) {
                for (auto& button : buttons) {
                    auto n = button.Press(number);
                    if (!seenNumbers[n]) {
                        seenNumbers[n] = true;
                        newNumbers.insert(n);
                    }
                }
            }

            numbers = newNumbers;
            if (numbers.size() == 0) { break; }
        }

        int sum = 0;
        for (int i = 0; i < 10000; i++) {
            if(seenNumbers[i]){sum += i;}
        }
        return sum;
    }

    AoC::DayResult::PuzzleResult Day05::A() {
        return Solve(3);
    }

    AoC::DayResult::PuzzleResult Day05::B() {
        return Solve();
    }
}