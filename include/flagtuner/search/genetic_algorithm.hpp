#pragma once

#include <cstddef>
#include <random>
#include <vector>

#include "flagtuner/search/fitness_function.hpp"
#include "flagtuner/search/genome.hpp"

namespace flagtuner::search {

// The GA's settings, with the defaults for the first version.
struct GaConfig {
    std::size_t populationSize = 10;
    std::size_t generations = 5;
    double mutationRate = 1.0 / 225.0;  // about one flag flipped per child
};

// What a run returns.
struct GaResult {
    Genome best;                                // the fastest genome found
    double bestTime = 0.0;                      // its score
    std::vector<double> bestTimePerGeneration;  // [0] = best of the random start
};

class GeneticAlgorithm {
public:
    // Throws std::invalid_argument if the config makes no sense
    // (population under 2, no generations, rate outside [0, 1]).
    GeneticAlgorithm(GaConfig config, FitnessFunction& fitness);

    [[nodiscard]] GaResult run(std::size_t genomeLength, std::mt19937& rng);

private:
    GaConfig config_;
    FitnessFunction& fitness_;
};

}