#include "Day12.h"

#include <queue>
#include <map>
#include <set>
#include <limits>

namespace AoC2026 {
    void Day12::Parse() {
        std::size_t i = 0;
        while (i < rawData.size()) {
            char mapId = rawData[i][rawData[i].length() - 3];
            i += 2;

            recursiveMaps[mapId] = {};
            while (rawData[i].length()) {
                recursiveMaps[mapId].push_back(rawData[i]);
                i++;
            }
            i++;

            mundaneMaps[mapId] = {};
            while (i < rawData.size() && rawData[i].length()) {
                mundaneMaps[mapId].push_back(rawData[i]);
                i++;
            }
            i += 2;
        }
    }

    void Day12::MundaneMapCost(std::vector<std::string>& map, char id, int dir) {
        std::vector<std::pair<int, int>> points = {};
        if (dir & TOP) { points.push_back({ map.size() / 2, 0 }); }
        if (dir & BOTTOM) { points.push_back({ map.size() / 2, map.size() - 1 }); }
        if (dir & LEFT) { points.push_back({ 0, map.size() / 2 }); }
        if (dir & RIGHT) { points.push_back({ map.size() - 1, map.size() / 2 }); }

        auto start = points[0];
        auto end = points[1];

        std::queue<std::tuple<int, int, int>> queue = {};
        queue.push({ start.first, start.second, 0 });
        std::set<std::pair<int, int>> seen = {};

        while (queue.size()) {
            auto [x, y, dist] = queue.front(); queue.pop();
            if (seen.contains({ x, y })) { continue; }
            seen.insert({ x, y });
            if (x == end.first && y == end.second) {
                if (!costCache.contains({ id, 0 })) { costCache[{ id, 0 }] = {}; }
                costCache[{ id, 0 }][dir] = dist;
                return;
            }
            if (x < 0 || y < 0 || x >= map.size() || y >= map.size()) { continue; }
            if (map[y][x] == '#') { continue; }
            queue.push({ x, y + 1, dist + 1 });
            queue.push({ x, y - 1, dist + 1 });
            queue.push({ x + 1, y, dist + 1 });
            queue.push({ x - 1, y, dist + 1 });
        }
        costCache[{ id, 0 }][dir] = std::numeric_limits<std::int64_t>::min();   // No path, give exorbitant cost to treat as impassible
    }

    std::int64_t Day12::Cost(char mapId, int depth, int fromDir, int toDir) {
        if (costCache.contains({ mapId, depth })
            && costCache[{mapId, depth}].contains(fromDir | toDir)) {
            return costCache[{mapId, depth}][fromDir | toDir];
        }

        auto map = recursiveMaps[mapId]; // Mundane maps are pre-calculated at depth 0, so will always be recursive maps here

        // The fact that recursive maps also are always entered/exited on the center tile is bullshit
        // from crafted input that ruined any enjoyment of the last day
        std::tuple<int, int, int> start = {};
        if (fromDir & TOP) { start = { map.size() / 2, 0, TOP }; }
        if (fromDir & BOTTOM) { start = { map.size() / 2, map.size() - 1, BOTTOM }; }
        if (fromDir & LEFT) { start = { 0, map.size() / 2, LEFT }; }
        if (fromDir & RIGHT) { start = { map.size() - 1, map.size() / 2, RIGHT }; }

        std::tuple<int, int, int> end = {};
        if (toDir & TOP) { end = { map.size() / 2, -1, BOTTOM }; }
        if (toDir & BOTTOM) { end = { map.size() / 2, map.size(), TOP }; }
        if (toDir & LEFT) { end = { -1, map.size() / 2, RIGHT }; }
        if (toDir & RIGHT) { end = { map.size(), map.size() / 2, LEFT }; }

        std::queue<std::tuple<int, int, int, std::int64_t>> queue = {};
        queue.push({ std::get<0>(start), std::get<1>(start), std::get<2>(start), 0 });
        std::map<std::tuple<int, int, int>, std::int64_t> seen = {};

        while (queue.size()) {
            auto [x, y, from, cost] = queue.front(); queue.pop();
            if (seen.contains({ x, y, from }) && seen[{x, y, from}] < cost) { continue; }
            seen[{ x, y, from }] = cost;
            if (cost < 0) { continue; }
            if (x < 0 || y < 0 || x >= map.size() || y >= map.size()) { continue; }

            if (from == TOP) {
                queue.push({ x, y + 1, TOP, cost + Cost(map[y][x], depth - 1, TOP, BOTTOM) + 1 });
                queue.push({ x - 1, y, RIGHT, cost + Cost(map[y][x], depth - 1, TOP, LEFT) + 1 });
                queue.push({ x + 1, y, LEFT, cost + Cost(map[y][x], depth - 1, TOP, RIGHT) + 1 });
            }
            else if (from == BOTTOM) {
                queue.push({ x, y - 1, BOTTOM, cost + Cost(map[y][x], depth - 1, BOTTOM, TOP) + 1 });
                queue.push({ x - 1, y, RIGHT, cost + Cost(map[y][x], depth - 1, BOTTOM, LEFT) + 1 });
                queue.push({ x + 1, y, LEFT, cost + Cost(map[y][x], depth - 1, BOTTOM, RIGHT) + 1 });
            }
            else if (from == LEFT) {
                queue.push({ x, y - 1, BOTTOM, cost + Cost(map[y][x], depth - 1, LEFT, TOP) + 1 });
                queue.push({ x, y + 1, TOP, cost + Cost(map[y][x], depth - 1, LEFT, BOTTOM) + 1 });
                queue.push({ x + 1, y, LEFT, cost + Cost(map[y][x], depth - 1, LEFT, RIGHT) + 1 });
            }
            else if (from == RIGHT) {
                queue.push({ x, y - 1, BOTTOM, cost + Cost(map[y][x], depth - 1, RIGHT, TOP) + 1 });
                queue.push({ x, y + 1, TOP, cost + Cost(map[y][x], depth - 1, RIGHT, BOTTOM) + 1 });
                queue.push({ x - 1, y, RIGHT, cost + Cost(map[y][x], depth - 1, RIGHT, LEFT) + 1 });
            }
        }

        if (!seen.contains(end)) {
            costCache[{mapId, depth}][fromDir | toDir] = std::numeric_limits<std::int64_t>::min();
        }else{
            costCache[{mapId, depth}][fromDir | toDir] = seen.at(end) - 1;
        }
        return costCache[{mapId, depth}][fromDir | toDir];
    }


    AoC::DayResult::PuzzleResult Day12::A() {
        for (auto& [key, map] : mundaneMaps) {
            for (auto& dir : dirPairs) {
                MundaneMapCost(map, key, dir);
            }
        }
        return Cost('T', 9);
    }

    AoC::DayResult::PuzzleResult Day12::B() {
        return "Merry Christmas!";
    }
}