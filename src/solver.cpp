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

    constexpr auto PRECOMPUTED_LOGS = [] {
        std::array<long double, N_COMBOS + 1> logs;
        logs[0] = -std::numeric_limits<long double>::infinity();  // This won't be used in practice.
        for (size_t c = 1; c <= N_COMBOS; ++c) {
            logs[c] = std::log(static_cast<long double>(c) / static_cast<long double>(N_COMBOS));
        }
        return logs;
    }();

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
        // Iterate through alphabet^6
        int n = alphabet.size();
        if (n > N_SLOTS) {
            std::string msg = "Error: Impossible to have more than " + std::to_string(N_SLOTS) + "unique numbers.";
            throw std::runtime_error(msg);
        }
        int total_permutations = std::pow(n, N_SLOTS);

        // A collection of {sequence, likelihood}
        Candidates candidates;
        long double total_likelihood = 0.;
        
        for (int i = 0; i < total_permutations; ++i) {
            std::array<int, N_SLOTS> S;
            int temp = i;
            for (int j = N_SLOTS - 1; j >= 0; --j) {
                S[j] = alphabet[temp % n];
                temp /= n;
            }

            long double log_likelihood = 0.;
            bool possible = true;
            for (const auto& [obs, weight] : obs_counts) {
                int c = count_subsequences(S, obs);
                if (c == 0) {
                    possible = false;
                    break;
                }
                // Likelihood = product of (count / 20)^ weight
                // Therefore, log_likelihood = sum of (weight * log(count / 20)
                log_likelihood += weight * PRECOMPUTED_LOGS[c];
            }

            if (possible) {
                long double likelihood = std::exp(log_likelihood);
                candidates.push_back({S, likelihood});
                total_likelihood += likelihood;
            }
        }

        // Sort by the descending order of the likelihood
        std::sort(candidates.begin(), candidates.end(), [](const auto& a, const auto& b){
            return a.second > b.second;
        });

        // Normalize the likelihood to obtain the posterior probabilities
        // and restore 1-indexing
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
