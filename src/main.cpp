/**
 * @brief Define the main function.
 */
#include <iostream>
#include <map>
#include <vector>

#include "io.hpp"
#include "solver.hpp"


int main(int argc, char* argv[]) {
    if (argc <= 1) {
        std::cerr << "Error: No input file!" << std::endl;
        return 1;
    }

    try {
        std::map<solution::Observation, int> obs_counts;
        std::vector<int> alphabet;
        solution::load_file(argv[1], obs_counts, alphabet);
        auto candidates = solution::solve(obs_counts, alphabet);
        solution::output(candidates);
    } catch (const std::exception& ex) {
        std::cerr << ex.what() << std::endl;
        return 1;
    }
    return 0;
}
