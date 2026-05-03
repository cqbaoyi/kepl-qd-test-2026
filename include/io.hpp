/**
 * @brief Define the input and output functions.
 */
#pragma once

#include <map>
#include <string>
#include <utility>
#include <vector>

#include "constants.hpp"
#include "observation.hpp"


namespace solution {

    void load_file(
        const std::string& path, 
        std::map<Observation, int>& obs_counts,
        std::vector<int>& alphabet
    );

    void output(const Candidates& candidates);

}  // namespace solution