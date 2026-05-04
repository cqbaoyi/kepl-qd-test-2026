#include <gtest/gtest.h>

#include <map>
#include <string>
#include <vector>

#include "io.hpp"
#include "solver.hpp"


using namespace solution;


void verify_candidates(
  const std::string& path,
  const Candidates& expected_candidates
) {
    std::map<Observation, int> obs_counts;
    std::vector<int> alphabet;
    load_file(path, obs_counts, alphabet);
    auto candidates = solve(obs_counts, alphabet);

    long double total_probability = 0.;
    for (const auto& cand: candidates) {
        total_probability += cand.second;
    }
    EXPECT_NEAR(total_probability, 1.0, 1e-10);

    for (size_t i = 0; i < expected_candidates.size(); ++i) {
        EXPECT_EQ(candidates[i].first, expected_candidates[i].first);
        EXPECT_NEAR(candidates[i].second, expected_candidates[i].second, 1e-10);
    }
}



TEST(SolverTest, TestCase0) {
    // The ground truth is [4, 27, 4, 27, 4, 27]
    std::string path = "tests/test_case_0.txt";

    verify_candidates(path, {
        {{4, 27, 27, 4, 4, 27}, 7.7657880491e-01},
        {{4, 27, 4, 27, 4, 27}, 1.9638296672e-01},
        {{27, 4, 4, 27, 4, 27}, 2.6934129155e-02},
        {{27, 4, 4, 27, 27, 4}, 1.0379533478e-04},
        {{27, 4, 27, 4, 4, 27}, 2.4686775364e-07},
        {{4, 27, 4, 27, 27, 4}, 5.7016480285e-08},
        {{4, 27, 27, 4, 27, 4}, 2.6456163584e-12},
        {{27, 4, 27, 4, 27, 4}, 1.1163079234e-14}
    });
}


TEST(SolverTest, TestCase1) {
    // The ground truth is [27, 27, 27, 5, 5, 5]
    std::string path = "tests/test_case_1.txt";

    verify_candidates(path, {
        {{27, 27, 27, 5, 5, 5}, 9.9999999988e-01},
        {{27, 27, 5, 27, 5, 5}, 1.1691043657e-10},
        {{27, 5, 27, 27, 5, 5}, 4.4676906257e-20},
        {{27, 27, 5, 5, 27, 5}, 1.2468504591e-20},
        {{5, 27, 27, 27, 5, 5}, 2.1499858814e-29},
        {{27, 27, 5, 5, 5, 27}, 1.6796764699e-31},
        {{27, 5, 27, 5, 27, 5}, 8.9410979335e-33},
        {{27, 5, 5, 27, 27, 5}, 3.8191421251e-44},
        {{5, 27, 27, 5, 27, 5}, 2.0329702996e-45},
        {{27, 5, 27, 5, 5, 27}, 1.5882580466e-47},
        {{5, 27, 27, 5, 5, 27}, 3.6112806961e-60},
        {{5, 27, 5, 27, 27, 5}, 3.4903833013e-64},
        {{27, 5, 5, 27, 5, 27}, 1.5959685877e-67},
        {{5, 27, 5, 27, 5, 27}, 1.4585846574e-87}    
    });
}


TEST(SolverTest, TestCase2) {
    // The ground truth is [9, 9, 9, 9, 9, 9]
    std::string path = "tests/test_case_2.txt";

    verify_candidates(path, {
        {{9, 9, 9, 9, 9, 9}, 1.0000000000e+00}
    });
}


TEST(SolverTest, TestCase3) {
    // The ground truth is [1, 2, 3, 4, 5, 6]
    std::string path = "tests/test_case_3.txt";

    verify_candidates(path, {
        {{1, 2, 3, 4, 5, 6}, 1.0000000000e+00}
    });
}
