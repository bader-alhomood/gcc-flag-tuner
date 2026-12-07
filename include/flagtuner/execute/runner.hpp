#pragma once

#include <cstddef>
#include <optional>
#include <string>
#include <vector>

namespace flagtuner::execute {

// The middle value once sorted (the average of the two middle ones if even).
// Throws std::invalid_argument if values is empty.
[[nodiscard]] double median(std::vector<double> values);

// Runs a compiled program several times and reports its typical run time.
class Runner {
public:
    // Throws std::invalid_argument if repeats is 0.
    explicit Runner(std::size_t repeats);

    // Each run must print its own time in seconds, as PolyBench does with
    // -DPOLYBENCH_TIME. Returns the median, or std::nullopt if any run
    // crashes or prints something that isn't a number.
    [[nodiscard]] std::optional<double> medianTime(const std::string& programPath) const;

private:
    std::size_t repeats_;
};

}