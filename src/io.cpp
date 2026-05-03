/**
 * @brief Define the input and output functions.
 */
#include "io.hpp"

#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>


namespace solution {

    void load_file(
        const std::string& path, 
        std::map<Observation, int>& obs_counts,
        std::vector<int>& alphabet
    ) {
        std::ifstream file(path);
        if (!file.is_open()) {
            throw std::runtime_error("Error: Cannot open the file!");
        }

        std::set<int> alphabet_set;
        std::string line;
        while (std::getline(file, line)) {
            std::replace(line.begin(), line.end(), ',', ' ');
            std::stringstream ss(line);
            Observation o;

            for (size_t i = 0; i < N_PER_SAMPLE; ++i) {
                if (!(ss >> o.elements_[i])) {
                    throw std::runtime_error("Error: Ill-formed input.");
                }
            }

            // File lines use 1-based animal ids; solver uses 0-based indices.
            for (size_t i = 0; i < N_PER_SAMPLE; ++i) {
                --o.elements_[i];
            }

            ++obs_counts[o];
            for (size_t i = 0; i < N_PER_SAMPLE; ++i) {
                alphabet_set.insert(o.elements_[i]);
            }
        }

        alphabet.assign(alphabet_set.begin(), alphabet_set.end());
    }


    void output(const Candidates& candidates) {
        std::cout << std::setprecision(10);
        for (const auto& cand: candidates) {
            std::cout << "[";
            for (size_t i = 0; i < N_SLOTS; ++i) {
                std::cout << cand.first[i];
                if (i + 1 < N_SLOTS) {
                    std::cout << ", ";
                }
            }
            std::cout << "], ";
            std::cout << std::scientific << cand.second << std::endl;
        }
    }

}  // namespace solution