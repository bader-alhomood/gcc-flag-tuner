#pragma once

#include "flagtuner/search/genome.hpp"

namespace flagtuner::search {

// Anything that can score a genome. Lower is better (run time in seconds).
// The GA only knows this interface, never gcc itself.
class FitnessFunction {
public:
    virtual ~FitnessFunction() = default;

    // Returns the genome's score. A genome that fails (doesn't compile,
    // gives wrong output) should score std::numeric_limits<double>::infinity().
    [[nodiscard]] virtual double evaluate(const Genome& genome) = 0;
};

}