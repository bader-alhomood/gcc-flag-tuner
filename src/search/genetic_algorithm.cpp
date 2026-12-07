#include "flagtuner/search/genetic_algorithm.hpp"

#include <algorithm>
#include <iterator>
#include <stdexcept>
#include <utility>

#include "flagtuner/search/operators.hpp"

namespace flagtuner::search {

namespace {

// Position of the lowest (fastest) time.
std::size_t indexOfBest(const std::vector<double>& times) {
    const auto it = std::min_element(times.begin(), times.end());
    return static_cast<std::size_t>(std::distance(times.begin(), it));
}

}

GeneticAlgorithm::GeneticAlgorithm(GaConfig config, FitnessFunction& fitness)
    : config_(config), fitness_(fitness) {
    if (config_.populationSize < 2) {
        throw std::invalid_argument("population size must be at least 2");
    }
    if (config_.generations < 1) {
        throw std::invalid_argument("generations must be at least 1");
    }
    if (config_.mutationRate < 0.0 || config_.mutationRate > 1.0) {
        throw std::invalid_argument("mutation rate must be between 0 and 1");
    }
}

GaResult GeneticAlgorithm::run(std::size_t genomeLength, std::mt19937& rng) {
    if (genomeLength == 0) {
        throw std::invalid_argument("genome length must be at least 1");
    }

    // Generation 0: random genomes, each scored once.
    std::vector<Genome> population;
    std::vector<double> times;
    for (std::size_t i = 0; i < config_.populationSize; ++i) {
        population.push_back(randomGenome(genomeLength, rng));
        times.push_back(fitness_.evaluate(population.back()));
    }

    GaResult result;
    result.bestTimePerGeneration.push_back(times[indexOfBest(times)]);

    for (std::size_t generation = 1; generation <= config_.generations; ++generation) {
        std::vector<Genome> nextPopulation;
        std::vector<double> nextTimes;

        // Elitism: the best genome always survives unchanged.
        const std::size_t best = indexOfBest(times);
        nextPopulation.push_back(population[best]);
        nextTimes.push_back(times[best]);

        // Fill the rest with children.
        while (nextPopulation.size() < config_.populationSize) {
            const Genome& parentA = population[tournamentSelect(times, rng)];
            const Genome& parentB = population[tournamentSelect(times, rng)];
            Genome child = uniformCrossover(parentA, parentB, rng);
            mutate(child, config_.mutationRate, rng);
            nextTimes.push_back(fitness_.evaluate(child));
            nextPopulation.push_back(std::move(child));
        }

        population = std::move(nextPopulation);
        times = std::move(nextTimes);
        result.bestTimePerGeneration.push_back(times[indexOfBest(times)]);
    }

    const std::size_t best = indexOfBest(times);
    result.best = population[best];
    result.bestTime = times[best];
    return result;
}

}