#include "flagtuner/core/flag_set.hpp"

#include <gtest/gtest.h>
#include <stdexcept>
#include <string>
#include <vector>

using flagtuner::core::FlagSet;

namespace {

// Two flags: -O3 leaves unroll-loops off, and turns tree-vectorize on.
FlagSet twoFlags() {
    return FlagSet({Flag("unroll-loops", false), Flag("tree-vectorize", true)});
}

const std::string inventory = std::string(FLAGTUNER_SOURCE_DIR) + "/results/inventory/";

}

TEST(FlagSetTest, GenomeMatchingO3GivesNoOptions) {
    EXPECT_TRUE(twoFlags().toOptions({false, true}).empty());
}

TEST(FlagSetTest, GenomeDifferingFromO3GivesOneOptionPerDifference) {
    const std::vector<std::string> expected = {"-funroll-loops", "-fno-tree-vectorize"};
    EXPECT_EQ(twoFlags().toOptions({true, false}), expected);
}

TEST(FlagSetTest, RejectsGenomeOfWrongLength) {
    EXPECT_THROW((void)twoFlags().toOptions({true}), std::invalid_argument);
}

TEST(FlagSetTest, LoadsTheRealGccInventory) {
    const FlagSet flags = FlagSet::fromInventory(inventory + "O3_enabled.txt",
                                                 inventory + "O3_disabled.txt");
    EXPECT_EQ(flags.size(), 225u);  // 225 on/off flags
}

TEST(FlagSetTest, MissingFileThrows) {
    EXPECT_THROW((void)FlagSet::fromInventory("no_such_file.txt", "no_such_file.txt"),
                 std::runtime_error);
}