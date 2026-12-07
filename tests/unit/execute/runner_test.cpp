#include "flagtuner/execute/runner.hpp"

#include <filesystem>
#include <gtest/gtest.h>
#include <stdexcept>
#include <string>

#include "flagtuner/compile/compiler.hpp"

using flagtuner::compile::Compiler;
using flagtuner::execute::median;
using flagtuner::execute::Runner;

namespace {

const std::string fixtures = std::string(FLAGTUNER_SOURCE_DIR) + "/tests/fixtures/";

// Compiles a fixture into /tmp and returns the path of the program.
std::string build(const std::string& source) {
    const std::string output =
        (std::filesystem::temp_directory_path() / ("flagtuner_" + source + ".bin")).string();
    const Compiler compiler("gcc", {fixtures + source});
    EXPECT_TRUE(compiler.compile({}, output));
    return output;
}

}

// ---- median ----------------------------------------------------------------

TEST(MedianTest, OddCountGivesTheMiddleValue) {
    EXPECT_DOUBLE_EQ(median({3.0, 1.0, 2.0}), 2.0);
}

TEST(MedianTest, EvenCountGivesTheAverageOfTheMiddleTwo) {
    EXPECT_DOUBLE_EQ(median({4.0, 1.0, 3.0, 2.0}), 2.5);
}

TEST(MedianTest, IgnoresOneVerySlowRun) {
    EXPECT_DOUBLE_EQ(median({1.0, 1.1, 9.0}), 1.1);
}

TEST(MedianTest, RejectsNoValues) {
    EXPECT_THROW((void)median({}), std::invalid_argument);
}

// ---- Runner ------------------------------------------------------------------

TEST(RunnerTest, ReadsTheTimeTheProgramPrints) {
    const Runner runner(3);
    const auto time = runner.medianTime(build("prints_time.c"));
    ASSERT_TRUE(time.has_value());
    EXPECT_DOUBLE_EQ(*time, 0.5);
}

TEST(RunnerTest, ReportsNothingWhenTheProgramFails) {
    const Runner runner(3);
    EXPECT_FALSE(runner.medianTime(build("crashes.c")).has_value());
}

TEST(RunnerTest, ReportsNothingWhenOutputIsNotANumber) {
    const Runner runner(3);
    EXPECT_FALSE(runner.medianTime(build("prints_text.c")).has_value());
}

TEST(RunnerTest, RejectsZeroRepeats) {
    EXPECT_THROW(Runner{0}, std::invalid_argument);
}