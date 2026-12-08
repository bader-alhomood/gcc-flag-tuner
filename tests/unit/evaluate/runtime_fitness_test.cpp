#include "flagtuner/evaluate/runtime_fitness.hpp"

#include <cmath>
#include <filesystem>
#include <gtest/gtest.h>
#include <string>

using flagtuner::compile::Compiler;
using flagtuner::core::FlagSet;
using flagtuner::evaluate::RuntimeFitness;
using flagtuner::execute::Runner;

namespace {

const std::string fixtures = std::string(FLAGTUNER_SOURCE_DIR) + "/tests/fixtures/";
const std::string binary = (std::filesystem::temp_directory_path() / "flagtuner_fitness_bin").string();

}

TEST(RuntimeFitnessTest, ScoresAGenomeByItsRunTime) {
    const FlagSet flags({Flag("unroll-loops", false)});
    const Compiler compiler("gcc", {fixtures + "prints_time.c"});
    const Runner runner(1);
    RuntimeFitness fitness(flags, compiler, runner, binary);
    EXPECT_DOUBLE_EQ(fitness.evaluate({true}), 0.5);
    EXPECT_EQ(fitness.evaluations(), 1u);
}

TEST(RuntimeFitnessTest, FailedCompileScoresInfinity) {
    const FlagSet flags({Flag("unroll-loops", false)});
    const Compiler compiler("gcc", {fixtures + "broken.c"});
    const Runner runner(1);
    RuntimeFitness fitness(flags, compiler, runner, binary);
    EXPECT_TRUE(std::isinf(fitness.evaluate({true})));
}