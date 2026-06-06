/**
 * @brief Define the solver functions.
 */
#pragma once

#include <map>
#include <set>

#include "constants.hpp"
#include "observation.hpp"


namespace solution {

    Candidates solve(
        const std::map<Observation, int>& obs_count,
        std::set<int> alphabet
    );

}  // namespace solution
