#include "Day10.h"
#include <queue>
#include <unordered_map>
#include <map>

namespace AoC2026 {
    void Day10::Parse() {
        bots = { {} };
        for (std::size_t y = 0; y < rawData.size(); y++) {
            if (rawData[y].size() == 0) { bots.push_back({}); }
            for (std::size_t x = 0; x < rawData[y].size(); x++) {
                if (rawData[y][x] == '@') {
                    bots.back().push_back({ x, y });
                }
            }
        }
    }

    std::uint64_t Day10::GetMinPathLength(std::size_t region, std::size_t botId) {
        std::queue<std::tuple<int, int, std::uint64_t>> queue = {};
        queue.push({ bots[region][botId].first, bots[region][botId].second, 0 });
        std::unordered_map<int, std::uint64_t> seen = {};
        while (queue.size()) {
            auto [x, y, distance] = queue.front(); queue.pop();
            if (rawData[y][x] == '#') { continue; }
            if (rawData[y][x] == 'S') { return distance; }

            auto idx = PosToIdx(x, y);
            if (seen.contains(idx)) { continue; }
            seen[idx] = distance;

            queue.push({ x, y + 1, distance + 1 });
            queue.push({ x, y - 1, distance + 1 });
            queue.push({ x + 1, y, distance + 1 });
            queue.push({ x - 1, y, distance + 1 });
        }
    }

    std::uint64_t Day10::GetMinPathLength(std::size_t region) {
        std::queue<std::pair<std::vector<int>, std::uint64_t>> queue = {};
        std::vector<int> ids = {};
        for (auto& bot : bots[region]) { ids.push_back(PosToIdx(bot.first, bot.second)); }
        queue.push({ ids, 0 });
        std::map<std::vector<int>, std::uint64_t> seen = {};
        while (queue.size()) {
            auto [ids, distance] = queue.front(); queue.pop();
            if (seen.contains(ids)) { continue; }
            seen[ids] = distance;

            std::vector<std::pair<int, int>> positions = {};
            bool done = true;
            for (auto& id : ids) {
                auto position = IdxToPos(id);
                if (rawData[position.second][position.first] != 'S') {
                    done = false;
                }
                positions.push_back(position);
            }
            if (done) { return distance; }


            bool canMoveUp = false;
            auto newUpIds = ids;
            for (int i = 0; i < positions.size(); i++) {
                if (rawData[positions[i].second - 1][positions[i].first] != '#') {
                    newUpIds[i] -= 100;
                    canMoveUp = true;
                }
            }

            bool canMoveDown = false;
            auto newDownIds = ids;
            for (int i = 0; i < positions.size(); i++) {
                if (rawData[positions[i].second + 1][positions[i].first] != '#') {
                    newDownIds[i] += 100;
                    canMoveDown = true;
                }
            }

            bool canMoveLeft = false;
            auto newLeftIds = ids;
            for (int i = 0; i < positions.size(); i++) {
                if (rawData[positions[i].second][positions[i].first - 1] != '#') {
                    newLeftIds[i] -= 1;
                    canMoveLeft = true;
                }
            }

            bool canMoveRight = false;
            auto newRightIds = ids;
            for (int i = 0; i < positions.size(); i++) {
                if (rawData[positions[i].second][positions[i].first + 1] != '#') {
                    newRightIds[i] += 1;
                    canMoveRight = true;
                }
            }

            if (canMoveUp) { queue.push({ newUpIds, distance + 1 }); }
            if (canMoveDown) { queue.push({ newDownIds, distance + 1 }); }
            if (canMoveLeft) { queue.push({ newLeftIds, distance + 1 }); }
            if (canMoveRight) { queue.push({ newRightIds, distance + 1 }); }
        }
    }

    AoC::DayResult::PuzzleResult Day10::A() {
        std::uint64_t res = 1;
        for (std::size_t region = 0; region < bots.size(); region++) {
            std::uint64_t regionTotal = 0;
            for (std::size_t bot = 0; bot < bots[region].size(); bot++) {
                regionTotal += GetMinPathLength(region, bot);
            }
            res *= regionTotal;
        }
        return res;
    }

    AoC::DayResult::PuzzleResult Day10::B() {
        std::uint64_t res = 1;
        for (std::size_t region = 0; region < bots.size(); region++) {
            res *= GetMinPathLength(region);
        }
        return res;
    }
}