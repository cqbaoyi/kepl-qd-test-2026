/**
 * @brief Define the observation data structure.
 */
#pragma once

#include <array>

#include "constants.hpp"


namespace solution {

    struct Observation {
        std::array<int, N_PER_SAMPLE> elements_;

        bool operator<(const Observation& other) const {
            for (size_t i = 0; i < N_PER_SAMPLE; ++i) {
                if (elements_[i] != other.elements_[i]) {
                    return elements_[i] < other.elements_[i];
                }
            }
            return false;
        }

    };

}  // namespace solution
