/**
 * @brief Define the input and output functions.
 */
#pragma once

#include <map>
#include <set>
#include <string>
#include <utility>

#include "constants.hpp"
#include "observation.hpp"


namespace solution {

    void load_file(
        const std::string& path, 
        std::map<Observation, int>& obs_counts,
        std::set<int>& alphabet
    );

    void output(const Candidates& candidates);

}  // namespace solution