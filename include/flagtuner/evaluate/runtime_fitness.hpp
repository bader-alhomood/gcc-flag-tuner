#pragma once

#include <cstddef>
#include <string>

#include "flagtuner/compile/compiler.hpp"
#include "flagtuner/core/flag_set.hpp"
#include "flagtuner/execute/runner.hpp"
#include "flagtuner/search/fitness_function.hpp"

namespace flagtuner::evaluate {

// Scores a genome by compiling the program with its flags and timing it.
// A failed compile or a crashed run scores infinity, so it never wins.
class RuntimeFitness : public search::FitnessFunction {
public:
    RuntimeFitness(const core::FlagSet& flags, const compile::Compiler& compiler,
                   const execute::Runner& runner, std::string binaryPath);

    [[nodiscard]] double evaluate(const search::Genome& genome) override;

    [[nodiscard]] std::size_t evaluations() const noexcept;

private:
    const core::FlagSet& flags_;
    const compile::Compiler& compiler_;
    const execute::Runner& runner_;
    std::string binaryPath_;
    std::size_t evaluations_ = 0;
};

}