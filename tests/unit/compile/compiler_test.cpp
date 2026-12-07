#include "flagtuner/compile/compiler.hpp"

#include <filesystem>
#include <gtest/gtest.h>
#include <string>
#include <vector>

using flagtuner::compile::Compiler;

namespace {

const std::string fixtures = std::string(FLAGTUNER_SOURCE_DIR) + "/tests/fixtures/";
const std::string output = (std::filesystem::temp_directory_path() / "flagtuner_test_bin").string();

}

TEST(CompilerTest, CommandPutsO3ThenOptionsThenProgramThenOutput) {
    const Compiler compiler("gcc", {"main.c", "-lm"});
    const std::vector<std::string> expected = {
        "gcc", "-O3", "-funroll-loops", "main.c", "-lm", "-o", "out"};
    EXPECT_EQ(compiler.commandFor({"-funroll-loops"}, "out"), expected);
}

TEST(CompilerTest, CompilesAValidProgram) {
    const Compiler compiler("gcc", {fixtures + "hello.c"});
    std::filesystem::remove(output);
    EXPECT_TRUE(compiler.compile({}, output));
    EXPECT_TRUE(std::filesystem::exists(output));
}

TEST(CompilerTest, CompilesWithExtraFlags) {
    const Compiler compiler("gcc", {fixtures + "hello.c"});
    EXPECT_TRUE(compiler.compile({"-funroll-loops", "-fno-tree-vectorize"}, output));
}

TEST(CompilerTest, ReportsFailureForBrokenCode) {
    const Compiler compiler("gcc", {fixtures + "broken.c"});
    EXPECT_FALSE(compiler.compile({}, output));
}

TEST(CompilerTest, ReportsFailureForUnknownFlag) {
    const Compiler compiler("gcc", {fixtures + "hello.c"});
    EXPECT_FALSE(compiler.compile({"-fthis-flag-does-not-exist"}, output));
}