#include "Day08.h"
#include <string>
#include <vector>
#include <sstream>
#include <utility>

namespace AoC2026 {
    void Day08::Parse() {
        seed = rawData[0].substr(6);
        start = std::stoull(rawData[1].substr(16));
        length = std::stoull(rawData[2].substr(17));
    }

    char Day08::GetLetter(std::size_t position) {
        if (position <= seed.length()) {
            return seed[position - 1];
        }

        position -= seed.length();
        std::size_t triNumIdx = std::round(std::sqrt(position * 2));
        std::size_t newPosition = triNumIdx * (triNumIdx + 1) / 2 - position;

        return GetLetter(newPosition + triNumIdx);
    }

    AoC::DayResult::PuzzleResult Day08::A() {
        std::string o = "";
        for (std::size_t i = 0; i < length; i++) {
            o += GetLetter(start + i);
        }
        return o;
    }

    AoC::DayResult::PuzzleResult Day08::B() {
        start += 100000000000000ull;
        std::string o = "";
        for (std::size_t i = 0; i < length; i++) {
            o += GetLetter(start + i);
        }
        return o;
    }
}