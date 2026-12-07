#include "flagtuner/search/genome.hpp"

namespace flagtuner::search {

Genome randomGenome(std::size_t length, std::mt19937& rng) {
    std::bernoulli_distribution coin(0.5);  // true half the time
    Genome genome(length);                  // `length` bits, all false
    for (std::size_t i = 0; i < length; ++i) {
        genome[i] = coin(rng);              // flip the coin for each bit
    }
    return genome;
}

}  // namespace flagtuner::search