#include <cassert>

#include <ctre.hpp>

#include <fmt/chrono.h>
#include <fmt/format.h>
#include <fmt/ranges.h>

import std;
import aoc;

namespace aoc2026::day01
{
[[maybe_unused]] constexpr auto trace = diagnostic::makeTracer<false>();

constexpr std::int64_t solve1(std::span<const std::string_view> lines)
{
    return 0;
}

constexpr std::int64_t solve2(std::span<const std::string_view> lines)
{
    return 0;
}

constexpr std::string_view example = R"()";
static_assert(solve1(text::lines(example)) == 0);
static_assert(solve2(text::lines(example)) == 0);
}  // namespace aoc2026::day01

int main(int argc, char* argv[])
{
    using namespace aoc2026;
    using namespace aoc2026::day01;
    namespace rv = std::views;
    namespace rng = std::ranges;

    const auto input = text::readFile(argc > 1 ? argv[1] : AOC_INPUT);
    const auto lines = text::lines(input);

    time::Stopwatch stopwatch;
    fmt::println("day01.1: {}", solve1(lines));
    fmt::println("day01.2: {}", solve2(lines));
    fmt::println("elapsed: {}", stopwatch.elapsed<time::Microseconds>());
    return 0;
}
