#include <exception>
#include <filesystem>
#include <iostream>
#include <random>
#include <string>
#include <vector>

#include "flagtuner/compile/compiler.hpp"
#include "flagtuner/core/flag_set.hpp"
#include "flagtuner/evaluate/runtime_fitness.hpp"
#include "flagtuner/execute/runner.hpp"
#include "flagtuner/search/genetic_algorithm.hpp"

using namespace flagtuner;

namespace {

// The gcc arguments for one PolyBench program, as in scripts/run_baselines.sh.
std::vector<std::string> polybenchArgs(const std::string& dir, const std::string& dataset) {
    const std::string pb = "benchmarks/polybench";
    const std::string name = std::filesystem::path(dir).filename().string();
    return {"-I", pb + "/utilities", "-I", pb + "/" + dir,
            pb + "/utilities/polybench.c", pb + "/" + dir + "/" + name + ".c",
            "-DPOLYBENCH_TIME", "-D" + dataset + "_DATASET", "-lm"};
}

}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cerr << "usage: flagtuner <polybench folder> <dataset> [population] [generations] [seed]\n"
                  << "  e.g. flagtuner stencils/seidel-2d MEDIUM 10 5 1\n";
        return 1;
    }
    const std::vector<std::string> args(argv + 1, argv + argc);
    search::GaConfig config;
    if (args.size() > 2) config.populationSize = std::stoul(args[2]);
    if (args.size() > 3) config.generations = std::stoul(args[3]);
    const auto seed = static_cast<unsigned>(args.size() > 4 ? std::stoul(args[4]) : 1);

    try {
        const auto flags = core::FlagSet::fromInventory("results/inventory/O3_enabled.txt",
                                                        "results/inventory/O3_disabled.txt");
        config.mutationRate = 1.0 / static_cast<double>(flags.size());
        const compile::Compiler compiler("gcc", polybenchArgs(args[0], args[1]));
        std::filesystem::create_directories("work/ga");
        const std::string binary = "work/ga/candidate";
        const execute::Runner careful(10);  // for -O3 and the final best
        const execute::Runner quick(3);     // for each genome during the search

        // 1. Plain -O3, the reference.
        if (!compiler.compile({}, binary)) {
            std::cerr << "error: plain -O3 failed to compile\n";
            return 1;
        }
        const auto o3Time = careful.medianTime(binary);
        if (!o3Time) {
            std::cerr << "error: plain -O3 failed to run\n";
            return 1;
        }
        std::cout << "-O3: " << *o3Time << " s\n";

        // 2. The GA.
        evaluate::RuntimeFitness fitness(flags, compiler, quick, binary);
        search::GeneticAlgorithm ga(config, fitness);
        std::mt19937 rng(seed);
        const auto result = ga.run(flags.size(), rng);

        // 3. Re-time the best genome the same way as -O3.
        const auto bestOptions = flags.toOptions(result.best);
        if (!compiler.compile(bestOptions, binary)) {
            std::cerr << "error: best genome failed to recompile\n";
            return 1;
        }
        const auto bestTime = careful.medianTime(binary);
        if (!bestTime) {
            std::cerr << "error: best genome failed to run\n";
            return 1;
        }

        // Summary.
        std::cout << "\n=== " << args[0] << " (" << args[1] << "), population "
                  << config.populationSize << ", " << config.generations
                  << " generations, seed " << seed << " ===\n";
        std::cout << "Evaluations: " << fitness.evaluations() << "\n";
        std::cout << "Best time per generation (speed-up over -O3):\n";
        for (std::size_t g = 0; g < result.bestTimePerGeneration.size(); ++g) {
            const double t = result.bestTimePerGeneration[g];
            std::cout << "  gen " << g << ": " << t << " s  (" << *o3Time / t << "x)\n";
        }
        std::cout << "\nRe-timed, median of 10 runs:\n";
        std::cout << "  -O3:      " << *o3Time << " s\n";
        std::cout << "  GA best:  " << *bestTime << " s  (" << *o3Time / *bestTime << "x)\n";
        std::cout << "Flags changed from -O3: " << bestOptions.size() << "\n";
        for (const auto& option : bestOptions) {
            std::cout << "  " << option << "\n";
        }
    } catch (const std::exception& e) {
        std::cerr << "error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}