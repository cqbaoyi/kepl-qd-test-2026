/**
 * @brief Define the solver functions.
 */
#include "solver.hpp"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>

namespace {

    using namespace solution;

    int count_subsequences(const std::array<int, N_SLOTS>& S, const Observation& O) {
        int count = 0;
        for (const auto& combo : COMBOS) {
            bool matches = true;
            for (size_t k = 0; k < N_PER_SAMPLE; ++k) {
                if (S[combo[k]] != O.elements_[k]) {
                    matches = false;
                    break;
                }
            }
            if (matches) {
                ++count;
            }
        }
        return count;
    }

}  // namespace


namespace solution {

    Candidates solve(
        const std::map<Observation, int>& obs_counts, 
        const std::vector<int>& alphabet
    ) {
        // A collection of {sequence, likelihood}
        Candidates candidates;
        long double total_likelihood = 0.;

        // Iterate through alphabet^6
        int n = alphabet.size();
        if (n > N_SLOTS) {
            std::cerr << "Error: Impossible to have more than " << std::to_string(N_SLOTS) << "unique numbers" << std::endl;
        }
        int total_permutations = std::pow(n, N_SLOTS);

        for (int i = 0; i < total_permutations; ++i) {
            std::array<int, N_SLOTS> S;
            int temp = i;
            for (int j = N_SLOTS - 1; j >= 0; --j) {
                S[j] = alphabet[temp % n];
                temp /= n;
            }

            long double likelihood = 1.;
            bool possible = true;
            for (const auto& [obs, weight] : obs_counts) {
                int c = count_subsequences(S, obs);
                if (c == 0) {
                    possible = false;
                    break;
                }
                // Likelihood = product of (count / 20)^ weight
                likelihood *= std::pow(static_cast<long double>(c) / 20., weight);
            }

            if (possible) {
                candidates.push_back({S, likelihood});
                total_likelihood += likelihood;
            }
        }

        // Sort by the descending order of the likelihood
        std::sort(candidates.begin(), candidates.end(), [](const auto& a, const auto& b){
            return a.second > b.second;
        });

        // Normalize the likelihood to obtain the probabilities
        if (total_likelihood > 0.) {
            for (auto& cand: candidates) {
                for (auto& slot: cand.first) {
                    ++slot;    // Convert to 1-indexed
                }
                cand.second /= total_likelihood;
            }
        }

        return candidates;
    }

}  // namespace solution
