/**
 * @brief Define a few constants and data structures.
 */
#pragma once

#include <array>
#include <vector>
#include <utility>


namespace solution {

    constexpr size_t N_SLOTS = 6;
    constexpr size_t N_PER_SAMPLE = 3;
    constexpr size_t N_COMBOS = 20;
    constexpr size_t N_SPECIES = 30;

    using Candidates = std::vector<std::pair<std::array<int, N_SLOTS>, long double>>;

    constexpr std::array<std::array<int, N_PER_SAMPLE>, N_COMBOS> COMBOS = {{
        {{0,1,2}}, {{0,1,3}}, {{0,1,4}}, {{0,1,5}},
        {{0,2,3}}, {{0,2,4}}, {{0,2,5}},
        {{0,3,4}}, {{0,3,5}}, 
        {{0,4,5}},
        {{1,2,3}}, {{1,2,4}}, {{1,2,5}},
        {{1,3,4}}, {{1,3,5}}, {{1,4,5}},
        {{2,3,4}}, {{2,3,5}}, 
        {{2,4,5}},
        {{3,4,5}}
    }};

}  // namespace solution