#include "flagtuner/core/flag_set.hpp"

#include <fstream>
#include <stdexcept>
#include <utility>

namespace flagtuner::core {

namespace {

// Adds one Flag for each "-fname" line in the file.
void readFlags(const std::string& path, bool enabledAtO3, std::vector<Flag>& flags) {
    std::ifstream file(path);
    if (!file) {
        throw std::runtime_error("cannot open flag list: " + path);
    }
    std::string line;
    while (std::getline(file, line)) {
        if (line.rfind("-f", 0) != 0) {
            continue;  // skip blank or unexpected lines
        }
        flags.emplace_back(line.substr(2), enabledAtO3);  // drop the "-f"
    }
}

}

FlagSet FlagSet::fromInventory(const std::string& enabledPath,
                               const std::string& disabledPath) {
    std::vector<Flag> flags;
    readFlags(enabledPath, true, flags);
    readFlags(disabledPath, false, flags);
    return FlagSet(std::move(flags));
}

FlagSet::FlagSet(std::vector<Flag> flags) : flags_(std::move(flags)) {}

std::size_t FlagSet::size() const noexcept {
    return flags_.size();
}

std::vector<std::string> FlagSet::toOptions(const std::vector<bool>& wanted) const {
    if (wanted.size() != flags_.size()) {
        throw std::invalid_argument("genome length must match the number of flags");
    }
    std::vector<std::string> options;
    for (std::size_t i = 0; i < flags_.size(); ++i) {
        if (const auto option = flags_[i].optionFor(wanted[i])) {
            options.push_back(*option);
        }
    }
    return options;
}

}