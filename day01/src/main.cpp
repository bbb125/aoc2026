#include <cassert>

#include <ctre.hpp>

import std;
import fmt;
import aoc;

namespace aoc2026::day01
{
namespace
{
[[maybe_unused]] constexpr auto trace = diagnostic::makeTracer<false>();

constexpr auto maxN = 1'000;
using Freq = std::array<int, maxN>;

constexpr Freq extractFrequencies(std::span<const std::string_view> lines)
{
    Freq freq{};
    for (auto line : lines)
    {
        if (auto m = ctre::match<"(-?\\d+)">(line))
        {
            const int n = m.get<1>().to_number<int>();
            assert(n >= 0 && n < maxN);
            freq[n]++;
        }
    }
    return freq;
}

constexpr auto makeIndexed(std::span<const int> values)
{
    return [values](std::size_t i)
    {
        return values[i];
    };
};

constexpr std::int64_t solve1(std::span<const int> freq)
{
    std::array<std::int64_t, 3> top{};

    std::ranges::partial_sort_copy(  //
        std::views::iota(0uz, freq.size()),
        top,
        std::greater{},
        makeIndexed(freq),
        makeIndexed(freq));
    return top[0] * top[1] * top[2];
}

constexpr std::int64_t solve2(std::span<const int> freq)
{
    std::array<std::int64_t, 3> bottom{};
    std::ranges::partial_sort_copy(  //
        std::views::iota(0uz, freq.size())
            | std::views::filter([&](auto i) { return freq[i] > 0; }),
        bottom,
        std::less{},
        makeIndexed(freq),
        makeIndexed(freq));
    return bottom[0] * bottom[1] * bottom[2];
}

constexpr std::string_view example = R"(57
57
55
57
76
78
57
45
43
78
43
76
43
78
57
45
57
76
43
43
76)";

static_assert(solve1(extractFrequencies(text::lines(example))) == 186276);

static_assert(solve2(extractFrequencies(text::lines(example))) == 193050);
}  // namespace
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
    auto freq = extractFrequencies(lines);
    fmt::println("day01.1: {}", solve1(freq));
    fmt::println("day01.2: {}", solve2(freq));
    fmt::println("elapsed: {}", stopwatch.elapsed<time::Microseconds>());
    return 0;
}
