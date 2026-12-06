import std;
import fmt;
import aoc;

namespace aoc2026::day02
{
[[maybe_unused]] constexpr auto trace = diagnostic::makeTracer<false>();

constexpr auto maxColor = 6;
constexpr int colorFromChar(char ch)
{
    switch (ch)
    {
    case 'r':
        return 0;
    case 'o':
        return 1;
    case 'y':
        return 2;
    case 'g':
        return 3;
    case 'b':
        return 4;
    case 'v':
        return 5;
    }
    std::unreachable();
}

constexpr auto colorView = std::views::transform(colorFromChar);

constexpr std::int64_t solve1(std::string_view text)
{
    return algorithm::sum(  //
        std::views::concat(std::views::single(0), text | colorView)
        | std::views::pairwise_transform(
            [](auto left, auto right)
            { return right > left ? right - left : right + maxColor - left; }));
}

static_assert(solve1("roygbv") == 11);
static_assert(solve1("vbgyor") == 30);
static_assert(solve1("vvvvvv") == 35);

constexpr std::int64_t solve2(std::string_view text)
{
    auto stepsBackFromRed = [](int color) { return (maxColor - color) % maxColor; };
    return std::ssize(text) * maxColor
           - std::ranges::max(text | colorView | std::views::transform(stepsBackFromRed));
}


static_assert(solve2("rr") == 12);
static_assert(solve2("oo") == 7);
static_assert(solve2("rybryb") == 32);
static_assert(solve2("vrvbvg") == 33);
static_assert(solve2("groovyyoyo") == 55);
static_assert(solve2("roygbvroygbvroygbv") == 103);

}  // namespace aoc2026::day02

int main(int argc, char* argv[])
{
    using namespace aoc2026;
    using namespace aoc2026::day02;
    namespace rv = std::views;
    namespace rng = std::ranges;

    const auto input = text::readFile(argc > 1 ? argv[1] : AOC_INPUT);

    time::Stopwatch stopwatch;
    fmt::println("day02.1: {}", solve1(input));
    fmt::println("day02.2: {}", solve2(input));
    fmt::println("elapsed: {}", stopwatch.elapsed<time::Microseconds>());
    return 0;
}
