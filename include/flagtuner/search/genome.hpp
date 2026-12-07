#pragma once

#include <cstddef>
#include <random>
#include <vector>

namespace flagtuner::search {

// One candidate solution: bit i says whether flag i should be on.
using Genome = std::vector<bool>;

// A genome of the given length where each bit is on with probability 0.5.
[[nodiscard]] Genome randomGenome(std::size_t length, std::mt19937& rng);

}