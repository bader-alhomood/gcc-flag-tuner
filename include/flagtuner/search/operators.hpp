#pragma once

#include <cstddef>
#include <random>
#include <vector>

#include "flagtuner/search/genome.hpp"

namespace flagtuner::search {

// Flips each bit on its own with probability `rate`.
// Throws std::invalid_argument if rate is outside [0, 1].
void mutate(Genome& genome, double rate, std::mt19937& rng);

// Makes a child where each bit is copied from parent a or parent b, 50/50.
// Throws std::invalid_argument if the parents have different lengths.
[[nodiscard]] Genome uniformCrossover(const Genome& a, const Genome& b,
                                      std::mt19937& rng);

// Picks two individuals at random and returns the index of the faster one
// (lower run time wins). Throws std::invalid_argument if `times` is empty.
[[nodiscard]] std::size_t tournamentSelect(const std::vector<double>& times,
                                           std::mt19937& rng);

} 