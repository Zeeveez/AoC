#pragma once
#include <vector>
#include <string>
#include <map>
#include <set>
#include "../../Shared/Day/Day.h"
#include "../../Helpers/GaussianElimination.h"

namespace AoC2026 {
    class Day07 : public AoC::Day<std::vector<std::string>, 2026, 7> {
    private:
        class Map {
        private:
            std::set<std::string> variables = {};
            std::map<std::string, std::pair<int, int>> knownPoints = {};
            std::map<std::string, std::vector<std::pair<std::string, std::string>>> midpoints = {};
            std::map<std::string, std::map<std::string, std::pair<int, int>>> offsets = {};

            void AddLocation(std::string location);
            std::pair<int, int> ReadOffset(std::string stringOffset);

        public:
            Map();
            Map(std::vector<std::string> locations);

            bool ExpandKnownRules();
            std::pair<int, int> Find(std::string target);

            void PrintSMT2();
        };

        Map map = {};

        void Parse() override;

        AoC::DayResult::PuzzleResult A() override;
        AoC::DayResult::PuzzleResult B() override;
    };
}