#include "flagtuner/search/operators.hpp"

#include <stdexcept>

namespace flagtuner::search {

void mutate(Genome& genome, double rate, std::mt19937& rng) {
    if (rate < 0.0 || rate > 1.0) {
        throw std::invalid_argument("mutation rate must be between 0 and 1");
    }
    std::bernoulli_distribution flip(rate);  // true with probability `rate`
    for (std::size_t i = 0; i < genome.size(); ++i) {
        if (flip(rng)) {
            genome[i] = !genome[i];          // on becomes off, off becomes on
        }
    }
}

Genome uniformCrossover(const Genome& a, const Genome& b, std::mt19937& rng) {
    if (a.size() != b.size()) {
        throw std::invalid_argument("parents must have the same length");
    }
    std::bernoulli_distribution takeFromA(0.5);
    Genome child(a.size());
    for (std::size_t i = 0; i < a.size(); ++i) {
        child[i] = takeFromA(rng) ? a[i] : b[i];
    }
    return child;
}

std::size_t tournamentSelect(const std::vector<double>& times, std::mt19937& rng) {
    if (times.empty()) {
        throw std::invalid_argument("cannot select from an empty population");
    }
    std::uniform_int_distribution<std::size_t> pick(0, times.size() - 1);
    const std::size_t first = pick(rng);
    const std::size_t second = pick(rng);
    return times[first] <= times[second] ? first : second;  // lower time wins
}

}  // namespace flagtuner::search