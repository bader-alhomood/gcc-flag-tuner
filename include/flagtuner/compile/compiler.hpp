#pragma once

#include <string>
#include <vector>

namespace flagtuner::compile {

// Builds one program with -O3 plus extra flags.
class Compiler {
public:
    // compilerPath: e.g. "gcc".
    // programArgs: everything except optimisation flags and the output name,
    // e.g. {"-I", "utils", "utils/polybench.c", "gemm.c", "-DPOLYBENCH_TIME", "-lm"}.
    Compiler(std::string compilerPath, std::vector<std::string> programArgs);

    // The full command: <compiler> -O3 <options...> <programArgs...> -o <output>
    [[nodiscard]] std::vector<std::string> commandFor(const std::vector<std::string>& options,
                                                      const std::string& outputPath) const;

    // Runs that command. Returns true if gcc succeeded.
    [[nodiscard]] bool compile(const std::vector<std::string>& options,
                               const std::string& outputPath) const;

private:
    std::string compilerPath_;
    std::vector<std::string> programArgs_;
};

}