#include "flagtuner/search/genetic_algorithm.hpp"

#include <algorithm>
#include <cmath>
#include <gtest/gtest.h>
#include <limits>
#include <stdexcept>

using flagtuner::search::FitnessFunction;
using flagtuner::search::GaConfig;
using flagtuner::search::GeneticAlgorithm;
using flagtuner::search::Genome;

namespace {

// Fake fitness: score = number of 1-bits, so the best genome is all zeros.
class CountOnesFitness : public FitnessFunction {
public:
    double evaluate(const Genome& genome) override {
        ++calls;
        return static_cast<double>(std::count(genome.begin(), genome.end(), true));
    }
    std::size_t calls = 0;
};

// Like CountOnes, but any genome with bit 0 on "fails to compile".
class FirstBitBreaksFitness : public FitnessFunction {
public:
    double evaluate(const Genome& genome) override {
        if (genome[0]) {
            return std::numeric_limits<double>::infinity();
        }
        return static_cast<double>(std::count(genome.begin(), genome.end(), true));
    }
};

GaConfig smallConfig() {
    GaConfig config;
    config.populationSize = 20;
    config.generations = 30;
    config.mutationRate = 1.0 / 50.0;
    return config;
}

}

TEST(GeneticAlgorithmTest, ImprovesOnTheRandomStart) {
    CountOnesFitness fitness;
    GeneticAlgorithm ga(smallConfig(), fitness);
    std::mt19937 rng(1);
    const auto result = ga.run(50, rng);
    // A random genome has about 25 ones; evolution should get well below that.
    EXPECT_LT(result.bestTime, result.bestTimePerGeneration.front() - 5.0);
}

TEST(GeneticAlgorithmTest, BestNeverGetsWorse) {
    CountOnesFitness fitness;
    GeneticAlgorithm ga(smallConfig(), fitness);
    std::mt19937 rng(2);
    const auto history = ga.run(50, rng).bestTimePerGeneration;
    for (std::size_t i = 1; i < history.size(); ++i) {
        EXPECT_LE(history[i], history[i - 1]);  // elitism keeps the best
    }
}

TEST(GeneticAlgorithmTest, HistoryHasStartPlusOneEntryPerGeneration) {
    CountOnesFitness fitness;
    GeneticAlgorithm ga(smallConfig(), fitness);
    std::mt19937 rng(3);
    EXPECT_EQ(ga.run(50, rng).bestTimePerGeneration.size(), 31u);
}

TEST(GeneticAlgorithmTest, UsesTheExpectedNumberOfEvaluations) {
    CountOnesFitness fitness;
    GeneticAlgorithm ga(smallConfig(), fitness);
    std::mt19937 rng(4);
    (void)ga.run(50, rng);
    EXPECT_EQ(fitness.calls, 20u + 30u * 19u);  // start + children (elite not re-timed)
}

TEST(GeneticAlgorithmTest, SameSeedGivesSameResult) {
    CountOnesFitness fitnessA;
    CountOnesFitness fitnessB;
    GeneticAlgorithm gaA(smallConfig(), fitnessA);
    GeneticAlgorithm gaB(smallConfig(), fitnessB);
    std::mt19937 rngA(5);
    std::mt19937 rngB(5);
    EXPECT_EQ(gaA.run(50, rngA).best, gaB.run(50, rngB).best);
}

TEST(GeneticAlgorithmTest, FailingGenomesNeverWin) {
    FirstBitBreaksFitness fitness;
    GeneticAlgorithm ga(smallConfig(), fitness);
    std::mt19937 rng(6);
    const auto result = ga.run(50, rng);
    EXPECT_TRUE(std::isfinite(result.bestTime));
    EXPECT_FALSE(result.best[0]);
}

TEST(GeneticAlgorithmTest, RejectsNonsenseConfig) {
    CountOnesFitness fitness;
    GaConfig tooSmall = smallConfig();
    tooSmall.populationSize = 1;
    GaConfig noGenerations = smallConfig();
    noGenerations.generations = 0;
    GaConfig badRate = smallConfig();
    badRate.mutationRate = 2.0;
    EXPECT_THROW((GeneticAlgorithm{tooSmall, fitness}), std::invalid_argument);
    EXPECT_THROW((GeneticAlgorithm{noGenerations, fitness}), std::invalid_argument);
    EXPECT_THROW((GeneticAlgorithm{badRate, fitness}), std::invalid_argument);
}