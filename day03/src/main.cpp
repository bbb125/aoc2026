import std;
import fmt;
import aoc;

namespace aoc2026::day03
{
[[maybe_unused]] constexpr auto trace = diagnostic::makeTracer<false>();

/**
 * Counts the squares whose four corners are trees. Every square is found from
 * exactly one corner P, with sides v = (i, d - i) and w = (d - i, -i) at a right
 * angle and i in [0, d). The grid-aligned squares are the ones with i == 0.
 */
constexpr std::int64_t countSquares(std::span<const std::string_view> lines, bool tilted)
{
    namespace sv = std::views;
    const auto size = std::ssize(lines);  // the map is square
    auto isTree = [&](auto coord)
    {
        auto [x, y] = coord;
        return 0 <= x && x < size && 0 <= y && y < size && lines[x][y] == '#';
    };
    return algorithm::sum(  //
        views::grid(size, size) | sv::filter(isTree)
        | sv::transform(
            [&](auto corner)
            {
                auto [x, y] = corner;
                // P + v + w = (x + d, ...) has to be on the map: d < size - x.
                // sum, not count_if: the lambda returns the number of squares for d
                return algorithm::sum(  //
                    sv::iota(1z, size - x)
                    | sv::transform(
                        [&](auto d)
                        {
                            return std::ranges::count_if(  //
                                sv::iota(0z, tilted ? d : 1z),
                                [&](auto i)
                                {
                                    return isTree(std::pair{x + i, y + d - i})  // P + v
                                           && isTree(std::pair{x + d, y + d - 2 * i})  // P + v + w
                                           && isTree(std::pair{x + d - i, y - i});  // P + w
                                });
                        }));
            }));
}

constexpr std::int64_t solve1(std::span<const std::string_view> lines)
{
    return countSquares(lines, false);
}

namespace test1
{
constexpr std::string_view example1 = R"(#...#
.....
.....
.....
#...#)";

constexpr std::string_view example2 = R"(.#..#
.....
.....
.#..#
.....)";


constexpr std::string_view example3 = R"(.....
.....
.##..
.##..
.....)";

constexpr std::string_view example4 = R"(#.###
.##.#
##.##
.#.#.
.##.#)";

static_assert(solve1(text::lines(example1)) == 1);
static_assert(solve1(text::lines(example2)) == 1);
static_assert(solve1(text::lines(example3)) == 1);
static_assert(solve1(text::lines(example4)) == 1);


constexpr std::string_view example5 = R"(#..#
.##.
.##.
#..#)";

constexpr std::string_view example6 = R"(#...#
.....
..#.#
.....
#.#.#)";


constexpr std::string_view example7 = R"(#...#..
.......
..#...#
.......
#...#..
.......
..#...#)";

constexpr std::string_view example8 = R"(.##..
.##.#
.....
#.##.
..##.)";

static_assert(solve1(text::lines(example5)) == 2);
static_assert(solve1(text::lines(example6)) == 2);
static_assert(solve1(text::lines(example7)) == 2);
static_assert(solve1(text::lines(example8)) == 2);


constexpr std::string_view example9 = R"(#.#.#
.....
#.#.#
.....
#.#.#)";
static_assert(solve1(text::lines(example9)) == 5);


constexpr std::string_view example10 = R"(#####
#####
#####
#####
#####)";
static_assert(solve1(text::lines(example10)) == 30);
}  // namespace test1


constexpr std::int64_t solve2(std::span<const std::string_view> lines)
{
    return countSquares(lines, true);
}

namespace test2
{
// the first map is test1::example1
constexpr std::string_view example2 = R"(.#...
....#
.....
#....
...#.)";

constexpr std::string_view example3 = R"(..#..
.....
#...#
.....
..#..)";

constexpr std::string_view example4 = R"(....#..
.......
#......
.......
......#
.......
..#....)";

static_assert(solve2(text::lines(test1::example1)) == 1);
static_assert(solve2(text::lines(example2)) == 1);
static_assert(solve2(text::lines(example3)) == 1);
static_assert(solve2(text::lines(example4)) == 1);


constexpr std::string_view example5 = R"(#..#..#
.......
.......
#..#..#
.......
.......
#..#..#)";

constexpr std::string_view example6 = R"(..#....
....#..
.#....#
...#...
#....#.
..#....
....#..)";

static_assert(solve2(text::lines(example5)) == 6);
static_assert(solve2(text::lines(example6)) == 6);


// same map as test1::example4, which has 1 grid-aligned square
static_assert(solve2(text::lines(test1::example4)) == 5);


constexpr std::string_view example8 = R"(#######
#######
#######
#######
#######
#######
#######)";
static_assert(solve2(text::lines(example8)) == 196);
}  // namespace test2
}  // namespace aoc2026::day03

int main(int argc, char* argv[])
{
    using namespace aoc2026;
    using namespace aoc2026::day03;

    const auto input = text::readFile(argc > 1 ? argv[1] : AOC_INPUT);
    const auto lines = text::lines(input);

    time::Stopwatch stopwatch;
    fmt::println("day03.1: {}", solve1(lines));
    fmt::println("day03.2: {}", solve2(lines));
    fmt::println("elapsed: {}", stopwatch.elapsed<time::Microseconds>());
    return 0;
}
