#include "flagtuner/search/genome.hpp"

#include <gtest/gtest.h>

using flagtuner::search::randomGenome;

TEST(GenomeTest, RandomGenomeHasRequestedLength) {
    std::mt19937 rng(42);
    EXPECT_EQ(randomGenome(225, rng).size(), 225u);
}

TEST(GenomeTest, SameSeedGivesSameGenome) {
    std::mt19937 rngA(7);
    std::mt19937 rngB(7);
    EXPECT_EQ(randomGenome(50, rngA), randomGenome(50, rngB));
}