#include "flagtuner/compile/compiler.hpp"

#include <cstdlib>
#include <sys/wait.h>
#include <utility>

namespace flagtuner::compile {

namespace {

// Wraps a word in single quotes so the shell treats it as one word,
// even if it contains spaces. A ' inside the word becomes '\''.
std::string shellQuote(const std::string& word) {
    std::string quoted = "'";
    for (const char c : word) {
        if (c == '\'') {
            quoted += "'\\''";
        } else {
            quoted += c;
        }
    }
    quoted += "'";
    return quoted;
}

}

Compiler::Compiler(std::string compilerPath, std::vector<std::string> programArgs)
    : compilerPath_(std::move(compilerPath)), programArgs_(std::move(programArgs)) {}

std::vector<std::string> Compiler::commandFor(const std::vector<std::string>& options,
                                              const std::string& outputPath) const {
    std::vector<std::string> command = {compilerPath_, "-O3"};
    command.insert(command.end(), options.begin(), options.end());
    command.insert(command.end(), programArgs_.begin(), programArgs_.end());
    command.push_back("-o");
    command.push_back(outputPath);
    return command;
}

bool Compiler::compile(const std::vector<std::string>& options,
                       const std::string& outputPath) const {
    std::string line;
    for (const auto& word : commandFor(options, outputPath)) {
        line += shellQuote(word) + " ";
    }
    line += "> /dev/null 2>&1";  // hide gcc's messages
    const int status = std::system(line.c_str());
    return status != -1 && WIFEXITED(status) && WEXITSTATUS(status) == 0;
}

}