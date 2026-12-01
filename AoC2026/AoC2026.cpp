#include "AoC2026.h"

int main()
{
    AoC::Year<2026> year;
    year.days.push_back(AoC2026::Day01().Run());
    std::cout << year;
}