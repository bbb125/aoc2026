#include <cassert>

#include <ctre.hpp>

import std;
import fmt;
import aoc;

namespace aoc2026::day08
{
[[maybe_unused]] constexpr auto trace = diagnostic::makeTracer<false>();

struct Input
{
    std::string_view seed;
    std::int64_t start;
    std::int64_t length;
};

constexpr std::optional<Input> parse(std::span<const std::string_view> in)
{
    using I = std::int64_t;
    if (in.size() < 3)
        return std::nullopt;
    auto a = ctre::match<R"(Seed: (\w+)\s*)">(in[0]);
    auto b = ctre::match<R"(Password start: (\d+)\s*)">(in[1]);
    auto c = ctre::match<R"(Password length: (\d+)\s*)">(in[2]);
    if (!a || !b || !c)
        return std::nullopt;
    return Input{.seed = a.get<1>().to_view(),
                 .start = b.get<1>().to_number<I>() - 1,
                 .length = c.get<1>().to_number<I>()};
}

// After seeing part II, decided to make part I dimension a constant (0 time),
// and use it as a cache for part I
template <std::size_t N>
constexpr auto makeMapping(std::size_t seedSize)
{
    std::array<std::size_t, N> mapping{};
    assert(seedSize >= 2 && seedSize <= N);

    std::iota(mapping.begin(), mapping.begin() + seedSize, 0uz);

    std::size_t out = seedSize;
    for (std::size_t g = 1; out < N; ++g)
        for (std::size_t j = 0; j < g && out < N; ++j)
            mapping[out++] = mapping[2 * (g - 1) - j];

    return mapping;
}


constexpr std::string solve1old(std::span<const std::string_view> lines)
{
    auto input = parse(lines);
    std::vector sequence(std::begin(input->seed), std::end(input->seed));

    for (std::int64_t i = 0; std::ssize(sequence) < input->start + input->length; ++i)
    {
        auto v = std::ranges::subrange(sequence.begin() + i,
                                       sequence.begin() + 2 * i + 1)
                 | std::views::reverse | std::ranges::to<std::string>();
        sequence.append_range(v);
    }
    return std::ranges::subrange(std::begin(sequence) + input->start,
                                 std::begin(sequence) + input->start + input->length)
           | std::ranges::to<std::string>();
}

constexpr std::string solve1(std::span<const std::string_view> lines)
{
    namespace sv = std::views;
    auto input = parse(lines);
    auto [seed, start, length] = *input;
    const auto mapping = makeMapping<1600>(std::size(seed));
    return mapping | sv::drop(start) | sv::take(length)
           | sv::transform([seed](auto i) { return seed[i]; })
           | std::ranges::to<std::string>();
}

// Group g has g letters, so the string after group g is seed + 1 + 2 + ... + g long.
constexpr std::int64_t groupSize(std::int64_t g, std::int64_t seedSize)
{
    return seedSize + g * (g + 1) / 2;
}

// Smallest g with groupSize(g) > x: solve g * (g + 1) / 2 = x - seedSize for g.
constexpr std::int64_t findGroup(std::int64_t x, std::int64_t seedSize)
{
    if (x < seedSize)
        return 0;

    return (1 + numerics::isqrt(1 + 8 * (x - seedSize))) / 2;
}

constexpr std::int64_t previousIndex(std::int64_t x, std::int64_t seedSize)
{
    assert(x >= seedSize && "letters of the seed are not copied from anywhere");
    auto g = findGroup(x, seedSize);
    auto offset = x - groupSize(g - 1, seedSize);

    return 2 * (g - 1) - offset;
}

constexpr char letterAt(std::string_view seed, std::int64_t x)
{
    while (x >= std::ssize(seed))
        x = previousIndex(x, std::ssize(seed));
    return seed[x];
}

constexpr std::int64_t part2Offset = 100'000'000'000'000;

constexpr std::string solve2(std::span<const std::string_view> lines)
{
    auto input = parse(lines);
    auto [seed, start, length] = *input;
    start += part2Offset;
    return std::views::iota(start, start + length)
           | std::views::transform([seed](auto x) { return letterAt(seed, x); })
           | std::ranges::to<std::string>();
}

constexpr std::string_view example = R"(Seed: abcde
Password start: 60
Password length: 8
)";
static_assert(parse(text::lines(example))->seed.size() == 5);
static_assert(solve1(text::lines(example)) == "dceacbed");
static_assert(solve2(text::lines(example)) == "edebcaac");
}  // namespace aoc2026::day08

int main(int argc, char* argv[])
{
    using namespace aoc2026;
    using namespace aoc2026::day08;

    fmt::print("day08.1 example: {}\n", solve1old(text::lines(example)));
    const auto input = text::readFile(argc > 1 ? argv[1] : AOC_INPUT);
    const auto lines = text::lines(input);

    fmt::println("day08.1 old: {}", solve1old(lines));

    time::Stopwatch stopwatch;
    fmt::println("day08.1: {}", solve1(lines));
    fmt::println("day08.2: {}", solve2(lines));
    fmt::println("elapsed: {}", stopwatch.elapsed<time::Microseconds>());
    return 0;
}
