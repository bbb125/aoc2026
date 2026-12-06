import std;
import fmt;
import aoc;

namespace aoc2026::day04
{
[[maybe_unused]] constexpr auto trace = diagnostic::makeTracer<false>();

constexpr bool repeatsWith(std::string_view barcode, std::int64_t period)
{
    for (std::int64_t i = 0; i < period; ++i)
    {
        char color = '?';
        for (auto j = i; j < std::ssize(barcode); j += period)
        {
            if (barcode[j] == '?')
                continue;
            if (color == '?')
                color = barcode[j];
            else if (color != barcode[j])
                return false;
        }
    }
    return true;
}

constexpr std::int64_t instructionCount(std::string_view barcode)
{
    std::int64_t period = 1;
    while (period < std::ssize(barcode) && not repeatsWith(barcode, period))
        ++period;
    return period;
}

static_assert(instructionCount("rgbrgbrgbr") == 3);
static_assert(instructionCount("?rv") == 2);
static_assert(instructionCount("o??v???y") == 5);
static_assert(instructionCount("??bg?v??") == 4);
static_assert(instructionCount("??b?????") == 1);
static_assert(instructionCount("???") == 1);

constexpr std::int64_t solve1(std::span<const std::string_view> lines)
{
    return algorithm::sum(lines | std::views::transform(instructionCount));
}

constexpr std::int64_t solve2(std::span<const std::string_view> lines)
{
    // the whole document is one barcode
    return instructionCount(lines | std::views::join | std::ranges::to<std::string>());
}

constexpr std::string_view example1 = R"(rgbrgbrgbr
?rv
o??v???y
??bg?v??
??b?????
???)";
static_assert(solve1(text::lines(example1)) == 16);

constexpr std::string_view example2 = R"(rro??
?g
?g???
??r?????
??g?
??
yy?v?o
???v
b?g??
?y??v?or
????r?o
??
?????
?r??v?r)";
static_assert(solve2(text::lines(example2)) == 16);
}  // namespace aoc2026::day04

int main(int argc, char* argv[])
{
    using namespace aoc2026;
    using namespace aoc2026::day04;

    const auto input = text::readFile(argc > 1 ? argv[1] : AOC_INPUT);
    const auto lines = text::lines(input);

    time::Stopwatch stopwatch;
    fmt::println("day04.1: {}", solve1(lines));
    fmt::println("day04.2: {}", solve2(lines));
    fmt::println("elapsed: {}", stopwatch.elapsed<time::Microseconds>());
    return 0;
}
