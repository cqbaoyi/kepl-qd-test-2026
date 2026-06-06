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
        std::set<int>& alphabet
    ) {
        std::ifstream file(path);
        if (!file.is_open()) {
            throw std::runtime_error("Error: Cannot open the file!");
        }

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

            ++obs_counts[o];
            for (size_t i = 0; i < N_PER_SAMPLE; ++i) {
                alphabet.insert(o.elements_[i]);
            }
        }
    }


    void output(const Candidates& candidates) {
        if (candidates.empty()) {
            std::cout << "Not found any probably because of inconsistent input data." << std::endl;
            return;
        }

        std::cout << std::setprecision(10);
        for (const auto& cand: candidates) {
            std::cout << "[";
            for (size_t i = 0; i < N_SLOTS; ++i) {
                if (cand.first[i] == 0) {
                    std::cout << "*";
                } else {
                    std::cout << cand.first[i];
                }
                if (i + 1 < N_SLOTS) {
                    std::cout << ", ";
                }
            }
            std::cout << "], ";
            std::cout << std::scientific << cand.second << std::endl;
        }
    }

}  // namespace solution