#include "flagtuner/execute/runner.hpp"

#include <algorithm>
#include <array>
#include <cstdio>
#include <stdexcept>
#include <sys/wait.h>

namespace flagtuner::execute {

namespace {

// Runs the program once and returns what it printed, or nothing if it failed.
std::optional<std::string> runOnce(const std::string& programPath) {
    const std::string command = "'" + programPath + "' 2>/dev/null";
    FILE* pipe = popen(command.c_str(), "r");
    if (pipe == nullptr) {
        return std::nullopt;
    }
    std::string output;
    std::array<char, 256> buffer{};
    while (fgets(buffer.data(), static_cast<int>(buffer.size()), pipe) != nullptr) {
        output += buffer.data();
    }
    const int status = pclose(pipe);
    if (status == -1 || !WIFEXITED(status) || WEXITSTATUS(status) != 0) {
        return std::nullopt;
    }
    return output;
}

}

double median(std::vector<double> values) {
    if (values.empty()) {
        throw std::invalid_argument("cannot take the median of no values");
    }
    std::sort(values.begin(), values.end());
    const std::size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2.0;
}

Runner::Runner(std::size_t repeats) : repeats_(repeats) {
    if (repeats_ == 0) {
        throw std::invalid_argument("repeats must be at least 1");
    }
}

std::optional<double> Runner::medianTime(const std::string& programPath) const {
    std::vector<double> times;
    for (std::size_t i = 0; i < repeats_; ++i) {
        const auto output = runOnce(programPath);
        if (!output) {
            return std::nullopt;
        }
        try {
            times.push_back(std::stod(*output));
        } catch (const std::exception&) {
            return std::nullopt;  // printed something that isn't a number
        }
    }
    return median(times);
}

}