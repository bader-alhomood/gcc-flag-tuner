#include "flagtuner/evaluate/runtime_fitness.hpp"

#include <iostream>
#include <limits>
#include <utility>

namespace flagtuner::evaluate {

RuntimeFitness::RuntimeFitness(const core::FlagSet& flags, const compile::Compiler& compiler,
                               const execute::Runner& runner, std::string binaryPath)
    : flags_(flags), compiler_(compiler), runner_(runner), binaryPath_(std::move(binaryPath)) {}

double RuntimeFitness::evaluate(const search::Genome& genome) {
    ++evaluations_;
    constexpr double failed = std::numeric_limits<double>::infinity();

    if (!compiler_.compile(flags_.toOptions(genome), binaryPath_)) {
        std::clog << "  evaluation " << evaluations_ << ": compile failed\n";
        return failed;
    }
    const auto time = runner_.medianTime(binaryPath_);
    if (!time) {
        std::clog << "  evaluation " << evaluations_ << ": run failed\n";
        return failed;
    }
    std::clog << "  evaluation " << evaluations_ << ": " << *time << " s\n";
    return *time;
}

std::size_t RuntimeFitness::evaluations() const noexcept {
    return evaluations_;
}

}