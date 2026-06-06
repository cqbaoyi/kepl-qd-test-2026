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
            bool match = true;
            for (size_t k = 0; k < N_PER_SAMPLE; ++k) {
                if (S[combo[k]] != O.elements_[k]) {
                    match = false;
                    break;
                }
            }
            if (match) {
                ++count;
            }
        }
        return count;
    }

}  // namespace


namespace solution {

    Candidates solve(
        const std::map<Observation, int>& obs_counts, 
        std::set<int> alphabet_set
    ) {
        // A collection of {sequence, log_likelihood}
        Candidates candidates;
        
        auto n_seen_species = alphabet_set.size();
        if (n_seen_species > N_SLOTS)
            return candidates;
        
        // Insert a generic unseen species
        if (n_seen_species < N_SLOTS)    
            alphabet_set.insert(0);
        
        std::vector<int> alphabet(alphabet_set.begin(), alphabet_set.end());
        int n = alphabet.size();
        int total_permutations = 1;
        for (size_t k = 0; k < N_SLOTS; ++k) 
            total_permutations *= n;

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
                // log(likelihood) = weight * log(count / 20), omitting 20
                log_likelihood += weight * std::log(static_cast<long double>(c));
            }

            if (possible) {
                int n_wild_slots = std::count(S.cbegin(), S.cend(), 0);
                int n_unseen_species = N_SPECIES - n_seen_species;
                // likelihood *= n_unseen_species ^ n_wild_slots
                if (n_wild_slots > 0)
                    log_likelihood += static_cast<long double>(n_wild_slots) * std::log(static_cast<long double>(n_unseen_species));
                candidates.push_back({S, log_likelihood});
            }
        }

        if (candidates.empty())
            return candidates;

        // Sort by the descending order of the log_likelihood
        std::sort(candidates.begin(), candidates.end(), [](const auto& a, const auto& b){
            return a.second > b.second;
        });

        // Normalize the likelihood to obtain the posterior probabilities
        long double maxlog = candidates.front().second;
        long double sum = 0.0L;
        for (const auto& c : candidates)
            sum += std::exp(c.second - maxlog);
        long double logZ = maxlog + std::log(sum);
        for (auto& c : candidates) 
            c.second = std::exp(c.second - logZ);

        return candidates;
    }

}  // namespace solution
