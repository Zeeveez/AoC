#pragma once
#include <vector>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include "../../Shared/Day/Day.h"

namespace AoC2026 {
    class Day09 : public AoC::Day<std::vector<std::string>, 2026, 9> {
    private:
        enum class TraceConnection {
            UP,
            DOWN,
            LEFT,
            RIGHT,
        };
        std::unordered_map<TraceConnection, std::unordered_map<TraceConnection, int>> baseScores = {
            {
                TraceConnection::UP,
                {
                    { TraceConnection::DOWN, 2 },
                    { TraceConnection::LEFT, 13 },
                    { TraceConnection::RIGHT, 11 },
                }
            },
            {
                TraceConnection::DOWN,
                {
                    { TraceConnection::UP, 2 },
                    { TraceConnection::LEFT, 7 },
                    { TraceConnection::RIGHT, 5 },
                }
            },
            {
                TraceConnection::LEFT,
                {
                    { TraceConnection::UP, 13 },
                    { TraceConnection::DOWN, 7 },
                    { TraceConnection::RIGHT, 3 },
                }
            },
            {
                TraceConnection::RIGHT,
                {
                    { TraceConnection::UP, 11 },
                    { TraceConnection::DOWN, 5 },
                    { TraceConnection::LEFT, 3 },
                }
            }
        };

        std::vector<std::vector<std::unordered_set<TraceConnection>>> map;
        std::vector<std::vector<int>> traceIndex;

        void Parse() override;
        void FloodTrace(std::size_t startX, std::size_t startY, int newTraceIndex);
        void FloodTrace(std::size_t x, std::size_t y);

        std::uint64_t Score(std::size_t x, std::size_t y);
        std::uint64_t Score();

        bool Collapse(bool blockSelfConnections = false);

        AoC::DayResult::PuzzleResult A() override;
        AoC::DayResult::PuzzleResult B() override;
    };
}