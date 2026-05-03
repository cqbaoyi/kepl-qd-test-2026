/**
 * @brief Define the solver functions.
 */
#pragma once

#include <map>
#include <vector>

#include "constants.hpp"
#include "observation.hpp"


namespace solution {

Candidates solve(
    const std::map<Observation, int>& obs_count,
    const std::vector<int>& alphabet);

}  // namespace solution
