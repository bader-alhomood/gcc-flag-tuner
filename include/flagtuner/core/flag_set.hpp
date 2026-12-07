#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include "flagtuner/core/flag.hpp"

namespace flagtuner::core {

// Every flag the GA can tune, in a fixed order: bit i of a genome is flag i.
class FlagSet {
public:
    // Reads two files of "-fname" lines: flags -O3 turns on, and flags it
    // leaves off. Throws std::runtime_error if a file can't be opened.
    [[nodiscard]] static FlagSet fromInventory(const std::string& enabledPath,
                                               const std::string& disabledPath);

    explicit FlagSet(std::vector<Flag> flags);

    [[nodiscard]] std::size_t size() const noexcept;

    // The options to add after -O3 so each flag ends up as `wanted` says.
    // Throws std::invalid_argument if wanted.size() != size().
    [[nodiscard]] std::vector<std::string> toOptions(const std::vector<bool>& wanted) const;

private:
    std::vector<Flag> flags_;
};

}