/**
 * @brief This file generates a input file for testing.
 */

#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <random>

#include "constants.hpp"


int main(int argc, char* argv[]) {

    using solution::N_SLOTS;
    using solution::N_PER_SAMPLE;

    // Parse the only command line argument --heavy, if provided,
    // generate a test case with heavy duplicates.
    bool heavy_duplicates = false;
    if (argc > 1 && std::string(argv[1]) == "--heavy") {
        heavy_duplicates = true;
    }

    // Initialize the random number generator
    std::random_device rd;
    std::mt19937 gen(rd());

    // Generate the ground truth S
    std::array<int, N_SLOTS> S;
    std::uniform_int_distribution<int> dist(1, 30);
    if (heavy_duplicates) {
        // Pick a smaller max number of unique numbers [1, 3]
        std::uniform_int_distribution<int> count_picker(1, 3);
        int num_distinct = count_picker(gen);
        std::vector<int> active_pool;
        for(int i = 0; i < num_distinct; ++i) {
            active_pool.push_back(dist(gen));
        }

        // Populate S using only the active pool
        std::uniform_int_distribution<int> pool_dist(0, active_pool.size() - 1);
        for(int i = 0; i < N_SLOTS; ++i) {
            S[i] = active_pool[pool_dist(gen)];
        }
    } else {
        std::generate(S.begin(), S.end(), [&](){
            return dist(gen);
        });
    }

    // Print the ground truth S
    std::cout << "The sequence is [";
    for (size_t i = 0; i < N_SLOTS; ++i) {
        std::cout << S[i];
        if (i < N_SLOTS - 1) {
            std::cout << ", ";
        }
    }
    std::cout << "]" << std::endl;

    // Output the test case to a file
    std::ofstream out("tests/test_case.txt");
    if (!out) {
        std::cerr << "Failed to open output file.\n";
        return 1;
    }

    // Sample from S while preserving the original relative order
    std::array<int, N_SLOTS> idx = {0, 1, 2, 3, 4, 5};
    // Note that in some cases, one can make a perfect deduction without making 100 observations.
    // But this is not important in this file.
    for (size_t i = 0; i < 100; ++i) {
        auto copy_idx = idx;
        std::shuffle(copy_idx.begin(), copy_idx.end(), gen);
        std::array<int, N_PER_SAMPLE> sample;
        std::copy(copy_idx.begin(), copy_idx.begin() + N_PER_SAMPLE, sample.begin());
        std::sort(sample.begin(), sample.end());
        out << S[sample[0]] << ", " << S[sample[1]] << ", " << S[sample[2]] << "\n";
    }

    std::cout << "Generated a test case into tests/test_case.txt" << std::endl;
    
    return 0;
}
