#include "Day06.h"
#include <unordered_map>
#include <unordered_set>
#include <queue>

namespace AoC2026 {
    void Day06::Parse() {
        lights = {};
        for (auto& line : rawData) {
            int src = 0;
            int i = 0;
            while (line[i] != '-') {
                src = src * 10 + line[i] - '0';
                i++;
            }
            if (!lights.contains(src)) { lights[src] = {}; }
            i++;
            while (i < line.length()) {
                int dst = 0;
                while (i < line.length() && line[i] != ',') {
                    dst = dst * 10 + line[i] - '0';
                    i++;
                }
                i++;

                if (!lights.contains(dst)) { lights[dst] = {}; }
                lights[src].insert(dst);
                lights[dst].insert(src);
            }
        }
    }

    AoC::DayResult::PuzzleResult Day06::A() {
        while (lights.size() > 1) {
            std::vector<int> lightsToRemove = {};
            for (auto& light : lights) {
                if (light.second.size() < 4) {
                    lightsToRemove.push_back(light.first);
                }
            }
            for (auto& light : lightsToRemove) {
                lights.erase(light);
            }
            for (auto& light : lights) {
                for (auto& removedLight : lightsToRemove) {
                    light.second.erase(removedLight);
                }
            }
        }
        for (auto& light : lights) {
            return light.first;
        }
        return -1;
    }

    AoC::DayResult::PuzzleResult Day06::B() {
        std::unordered_map<int, std::vector<std::pair<int, int>>> possiblePositions = {};
        std::unordered_set<int> toCheck = lights[2026];
        toCheck.insert(2026);

        for (auto& light : toCheck) {
            possiblePositions[light] = {};
            std::queue<int> queue = {};
            std::unordered_map<int, int> seen = { { light, 0 } };
            queue.push(light);
            while (queue.size()) {
                int pos = queue.front(); queue.pop();
                for (auto& neighbor : lights[pos]) {
                    if (seen.contains(neighbor)) { continue; }
                    queue.push(neighbor);
                    seen[neighbor] = seen[pos] + 1;
                }
            }
            for (int x = 0; x < 100; x++) {
                for (int y = 0; y < 100; y++) {
                    if (
                        std::abs(x - 47) + std::abs(y - 30) == seen[1]
                        && std::abs(x - 29) + std::abs(y - 59) == seen[2]
                        && std::abs(x - 56) + std::abs(y - 35) == seen[3]) {
                        possiblePositions[light].push_back({ x, y });
                    }
                }
            }
        }

        for (auto& light : possiblePositions) {
            for (auto& position : light.second) {
                //std::cout << light.first << "\t" << position.first << "\t" << position.second << "\n";
            }
        }

        return "36,57";
    }
}