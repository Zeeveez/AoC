#include "Day09.h"
#include <cstdint>
#include <iostream>
#include <queue>

namespace AoC2026 {
    void Day09::Parse() {
        map = {};
        traceIndex = {};
        for (std::size_t y = 0; y < rawData.size(); y++) {
            map.push_back({});
            traceIndex.push_back({});
            for (std::size_t x = 0; x < rawData[y].size(); x++) {
                traceIndex.back().push_back(0);
                switch (rawData[y][x]) {
                case '#':
                    map.back().push_back({});
                    break;
                case 'F':
                    map.back().push_back({ TraceConnection::DOWN, TraceConnection::RIGHT });
                    break;
                case '7':
                    map.back().push_back({ TraceConnection::DOWN, TraceConnection::LEFT });
                    break;
                case 'L':
                    map.back().push_back({ TraceConnection::UP, TraceConnection::RIGHT });
                    break;
                case 'J':
                    map.back().push_back({ TraceConnection::UP, TraceConnection::LEFT });
                    break;
                case '-':
                    map.back().push_back({ TraceConnection::LEFT, TraceConnection::RIGHT });
                    break;
                case '|':
                    map.back().push_back({ TraceConnection::UP, TraceConnection::DOWN });
                    break;
                default:
                    map.back().push_back({});
                    if (y > 0) { map.back().back().insert(TraceConnection::UP); }
                    if (y < rawData.size() - 1) { map.back().back().insert(TraceConnection::DOWN); }
                    if (x > 0) { map.back().back().insert(TraceConnection::LEFT); }
                    if (x < rawData[y].size() - 1) { map.back().back().insert(TraceConnection::RIGHT); }
                    break;
                }
            }
        }

        int currentTraceIdx = 1;
        for (std::size_t y = 0; y < rawData.size(); y++) {
            for (std::size_t x = 0; x < rawData[y].size(); x++) {
                if (map[y][x].size() && !traceIndex[y][x]) {
                    FloodTrace(x, y, currentTraceIdx++);
                }
            }
        }
    }

    void Day09::FloodTrace(std::size_t startX, std::size_t startY, int newTraceIndex) {
        std::queue<std::pair<std::size_t, std::size_t>> queue = {};
        queue.push({ startX, startY });
        while (queue.size()) {
            auto [x, y] = queue.front(); queue.pop();
            if (y < 0 || x < 0 || y >= map.size() || x >= map[y].size()) { continue; }
            if (traceIndex[y][x] == newTraceIndex) { continue; }
            traceIndex[y][x] = newTraceIndex;
            if (map[y][x].size() == 2) {
                if (map[y][x].contains(TraceConnection::UP)) { queue.push({ x, y - 1 }); }
                if (map[y][x].contains(TraceConnection::DOWN)) { queue.push({ x, y + 1 }); }
                if (map[y][x].contains(TraceConnection::LEFT)) { queue.push({ x - 1, y }); }
                if (map[y][x].contains(TraceConnection::RIGHT)) { queue.push({ x + 1, y }); }
            }
        }
    }

    void Day09::FloodTrace(std::size_t x, std::size_t y) {
        if (map[y][x].contains(TraceConnection::UP)) { FloodTrace(x, y - 1, traceIndex[y][x]); }
        if (map[y][x].contains(TraceConnection::DOWN)) { FloodTrace(x, y + 1, traceIndex[y][x]); }
        if (map[y][x].contains(TraceConnection::LEFT)) { FloodTrace(x - 1, y, traceIndex[y][x]); }
        if (map[y][x].contains(TraceConnection::RIGHT)) { FloodTrace(x + 1, y, traceIndex[y][x]); }
    }

    std::uint64_t Day09::Score(std::size_t x, std::size_t y) {
        if (map[y][x].size() != 2) { return 0; }
        return (1 + y + 1000 * x) * baseScores[*map[y][x].begin()][*--map[y][x].end()];
    }

    std::uint64_t Day09::Score() {
        std::uint64_t score = 0;
        for (std::size_t y = 0; y < map.size(); y++) {
            for (std::size_t x = 0; x < map[y].size(); x++) {
                score += Score(x, y);
            }
        }
        return score;
    }

    bool Day09::Collapse(bool blockSelfConnections) {
        bool changed = false;

        // Remove connections from adjacent where current does not connect
        for (std::size_t y = 0; y < map.size(); y++) {
            for (std::size_t x = 0; x < map[y].size(); x++) {
                if (y > 0 && !map[y][x].contains(TraceConnection::UP)) {
                    changed |= map[y - 1][x].erase(TraceConnection::DOWN);
                    if (map[y - 1][x].size() == 2) { FloodTrace(x, y - 1); }
                }
                if (y < map.size() - 1 && !map[y][x].contains(TraceConnection::DOWN)) {
                    changed |= map[y + 1][x].erase(TraceConnection::UP);
                    if (map[y + 1][x].size() == 2) { FloodTrace(x, y + 1); }
                }
                if (x > 0 && !map[y][x].contains(TraceConnection::LEFT)) {
                    changed |= map[y][x - 1].erase(TraceConnection::RIGHT);
                    if (map[y][x - 1].size() == 2) { FloodTrace(x - 1, y); }
                }
                if (x < map[y].size() - 1 && !map[y][x].contains(TraceConnection::RIGHT)) {
                    changed |= map[y][x + 1].erase(TraceConnection::LEFT);
                    if (map[y][x + 1].size() == 2) { FloodTrace(x + 1, y); }
                }
            }
        }

        // Force layout where there are 2 connections leading into the same cell
        for (std::size_t y = 0; y < map.size(); y++) {
            for (std::size_t x = 0; x < map[y].size(); x++) {
                if (map[y][x].size() <= 2) { continue; }
                std::unordered_set<TraceConnection> forcedTraces = {};
                if (y > 0 && map[y - 1][x].size() == 2 && map[y - 1][x].contains(TraceConnection::DOWN)) { forcedTraces.insert(TraceConnection::UP); }
                if (y < map.size() - 1 && map[y + 1][x].size() == 2 && map[y + 1][x].contains(TraceConnection::UP)) { forcedTraces.insert(TraceConnection::DOWN); }
                if (x > 0 && map[y][x - 1].size() == 2 && map[y][x - 1].contains(TraceConnection::RIGHT)) { forcedTraces.insert(TraceConnection::LEFT); }
                if (x < map[y].size() - 1 && map[y][x + 1].size() == 2 && map[y][x + 1].contains(TraceConnection::LEFT)) { forcedTraces.insert(TraceConnection::RIGHT); }
                if (forcedTraces.size() == 2) {
                    map[y][x] = forcedTraces;

                    if (forcedTraces.contains(TraceConnection::UP)) { FloodTrace(x, y - 1, traceIndex[y][x]); }
                    if (forcedTraces.contains(TraceConnection::DOWN)) { FloodTrace(x, y + 1, traceIndex[y][x]); }
                    if (forcedTraces.contains(TraceConnection::LEFT)) { FloodTrace(x - 1, y, traceIndex[y][x]); }
                    if (forcedTraces.contains(TraceConnection::RIGHT)) { FloodTrace(x + 1, y, traceIndex[y][x]); }
                    changed = true;
                }
            }
        }

        // Block connections between un-determined cells where they're known to share the same trace, as this would result in a loop
        if (blockSelfConnections) {
            for (std::size_t y = 0; y < map.size(); y++) {
                for (std::size_t x = 0; x < map[y].size(); x++) {
                    if (map[y][x].size() <= 2) { continue; }
                    if (!traceIndex[y][x]) { continue; }
                    if (y > 0 && map[y][x].contains(TraceConnection::UP) && map[y - 1][x].size() > 2 && traceIndex[y][x] == traceIndex[y - 1][x]) { map[y][x].erase(TraceConnection::UP); }
                    if (y < map.size() - 1 && map[y][x].contains(TraceConnection::DOWN) && map[y + 1][x].size() > 2 && traceIndex[y][x] == traceIndex[y + 1][x]) { map[y][x].erase(TraceConnection::DOWN); }
                    if (x > 0 && map[y][x].contains(TraceConnection::LEFT) && map[y][x - 1].size() > 2 && traceIndex[y][x] == traceIndex[y][x - 1]) { map[y][x].erase(TraceConnection::LEFT); }
                    if (x < map[y].size() - 1 && map[y][x].contains(TraceConnection::RIGHT) && map[y][x + 1].size() > 2 && traceIndex[y][x] == traceIndex[y][x + 1]) { map[y][x].erase(TraceConnection::RIGHT); }
                }
            }
        }
        return changed;
    }

    AoC::DayResult::PuzzleResult Day09::A() {
        while (Collapse()) {};
        return Score();
    }

    AoC::DayResult::PuzzleResult Day09::B() {
        while (Collapse(true)) {};
        return Score();
    }
}