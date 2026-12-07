#include "flagtuner/search/operators.hpp"

#include <gtest/gtest.h>
#include <stdexcept>

using flagtuner::search::Genome;
using flagtuner::search::mutate;
using flagtuner::search::tournamentSelect;
using flagtuner::search::uniformCrossover;

// ---- mutate ----------------------------------------------------------------

TEST(MutateTest, RateZeroChangesNothing) {
    std::mt19937 rng(1);
    Genome genome = {true, false, true, true, false};
    const Genome before = genome;
    mutate(genome, 0.0, rng);
    EXPECT_EQ(genome, before);
}

TEST(MutateTest, RateOneFlipsEveryBit) {
    std::mt19937 rng(1);
    Genome genome = {true, false, true, true, false};
    mutate(genome, 1.0, rng);
    EXPECT_EQ(genome, (Genome{false, true, false, false, true}));
}

TEST(MutateTest, RejectsRateOutsideZeroToOne) {
    std::mt19937 rng(1);
    Genome genome(5);
    EXPECT_THROW(mutate(genome, 1.5, rng), std::invalid_argument);
    EXPECT_THROW(mutate(genome, -0.1, rng), std::invalid_argument);
}

// ---- uniformCrossover --------------------------------------------------------

TEST(CrossoverTest, IdenticalParentsGiveTheSameChild) {
    std::mt19937 rng(1);
    const Genome parent = {true, false, true, false};
    EXPECT_EQ(uniformCrossover(parent, parent, rng), parent);
}

TEST(CrossoverTest, ChildTakesBitsFromBothParents) {
    std::mt19937 rng(1);
    const Genome allOn(100, true);
    const Genome allOff(100, false);
    const Genome child = uniformCrossover(allOn, allOff, rng);
    ASSERT_EQ(child.size(), 100u);
    EXPECT_NE(child, allOn);   // not a copy of parent A
    EXPECT_NE(child, allOff);  // not a copy of parent B
}

TEST(CrossoverTest, RejectsParentsOfDifferentLengths) {
    std::mt19937 rng(1);
    EXPECT_THROW((void)uniformCrossover(Genome(3), Genome(4), rng),
                 std::invalid_argument);
}

// ---- tournamentSelect --------------------------------------------------------

TEST(TournamentTest, FasterIndividualsArePickedMoreOften) {
    std::mt19937 rng(1);
    const std::vector<double> times = {3.0, 1.0, 2.0};  // #1 fastest, #0 slowest
    std::vector<int> wins(3, 0);
    for (int i = 0; i < 1000; ++i) {
        ++wins[tournamentSelect(times, rng)];
    }
    EXPECT_GT(wins[1], wins[2]);  // fastest beats middle
    EXPECT_GT(wins[2], wins[0]);  // middle beats slowest
}

TEST(TournamentTest, SingleIndividualIsAlwaysPicked) {
    std::mt19937 rng(1);
    EXPECT_EQ(tournamentSelect({5.0}, rng), 0u);
}

TEST(TournamentTest, RejectsEmptyPopulation) {
    std::mt19937 rng(1);
    EXPECT_THROW((void)tournamentSelect({}, rng), std::invalid_argument);
}