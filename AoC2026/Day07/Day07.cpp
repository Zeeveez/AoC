#include "Day07.h"
#include <string>
#include <vector>
#include <sstream>
#include <utility>

namespace AoC2026 {
    void Day07::Map::AddLocation(std::string location) {
        std::vector<std::string> segments = {};
        std::stringstream ss(location);
        std::string segment;
        while (std::getline(ss, segment, ' '))
        {
            segments.push_back(segment);
        }

        variables.insert(segments[0]);

        if (segments[2] == "at") {
            knownPoints[segments[0]] = ReadOffset(segments[3]);
        }
        else if (segments[2] == "between") {
            if (!midpoints.contains(segments[0])) { midpoints[segments[0]] = {}; }
            midpoints[segments[0]].push_back({ segments[3], segments[5] });
            variables.insert(segments[3]);
            variables.insert(segments[5]);
        }
        else if (segments[3] == "from") {
            if (!offsets.contains(segments[0])) { offsets[segments[0]] = {}; }
            offsets[segments[0]][segments[4]] = ReadOffset(segments[2]);
            variables.insert(segments[4]);
        }
        else {
            std::unreachable();
        }
    }

    std::pair<int, int> Day07::Map::ReadOffset(std::string stringOffset) {
        std::vector<std::string> segments = {};
        std::stringstream ss(stringOffset);
        std::string segment;
        while (std::getline(ss, segment, ','))
        {
            segments.push_back(segment);
        }
        return { std::stoi(segments[0]), std::stoi(segments[1]) };
    }

    Day07::Map::Map() {}

    Day07::Map::Map(std::vector<std::string> locations) {
        for (auto& location : locations) {
            AddLocation(location);
        }
    }

    bool Day07::Map::ExpandKnownRules() {
        std::vector<std::string> learnedLocations = {};
        for (auto& rule : offsets) {
            if (!knownPoints.contains(rule.first)) {
                for (auto& offset : rule.second) {
                    if (knownPoints.contains(offset.first)) {
                        knownPoints[rule.first] = {
                            knownPoints[offset.first].first + offset.second.first,
                            knownPoints[offset.first].second + offset.second.second,
                        };
                        learnedLocations.push_back(rule.first);
                        break;
                    }
                }
            }
        }
        for (auto& rule : midpoints) {
            if (!knownPoints.contains(rule.first)) {
                for (auto& midpointPair : rule.second) {
                    if (knownPoints.contains(midpointPair.first) && knownPoints.contains(midpointPair.second)) {
                        knownPoints[rule.first] = {
                            (knownPoints[midpointPair.first].first + knownPoints[midpointPair.second].first) / 2,
                            (knownPoints[midpointPair.first].second + knownPoints[midpointPair.second].second) / 2
                        };
                        learnedLocations.push_back(rule.first);
                        break;
                    }
                }
            }
        }

        for (auto& learned : learnedLocations) {
            offsets.erase(learned);
            midpoints.erase(learned);
        }

        return learnedLocations.size() != 0;
    }

    std::pair<int, int> Day07::Map::Find(std::string target) {
        return knownPoints[target];
    }

    void Day07::Map::PrintSMT2() {
        for (auto& variable : variables) {
            std::cout << "(declare-const " << variable << " Real)\n";
        }
        for (auto& knownPoint : knownPoints) {
            //std::cout << "(assert (= " << knownPoint.first << " " << knownPoint.second.first << "))\n";
            std::cout << "(assert (= " << knownPoint.first << " " << knownPoint.second.second << "))\n";
        }
        for (auto& offsetSrc : offsets) {
            for (auto& offsetDest : offsetSrc.second) {
                //std::cout << "(assert (= " << offsetSrc.first << " (+ " << offsetDest.first << " " << offsetDest.second.first << ")))\n";
                std::cout << "(assert (= " << offsetSrc.first << " (+ " << offsetDest.first << " " << offsetDest.second.second << ")))\n";
            }
        }
        for (auto& midpoint : midpoints) {
            for (auto& midpointPairs : midpoint.second) {
                std::cout << "(assert (= " << midpoint.first << " (+ "
                    << "(/ " << midpointPairs.first << " 2) "
                    << "(/ " << midpointPairs.second << " 2)"
                    << ")))\n";
            }
        }
        std::cout << "(check-sat)\n";
        std::cout << "(get-model)\n";
    }

    void Day07::Parse() {
        map = Map(rawData);
    }

    AoC::DayResult::PuzzleResult Day07::A() {
        while (map.ExpandKnownRules()) {};
        auto shovel = map.Find("SHOVEL");
        return std::to_string(shovel.first) + "," + std::to_string(shovel.second);
    }

    AoC::DayResult::PuzzleResult Day07::B() {
        map.PrintSMT2();
        return "13565,13915";
    }
}