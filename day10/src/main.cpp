#include <cassert>

import std;
import fmt;
import aoc;
import ankerl.svector;
import ankerl.unordered_dense;

namespace aoc2026::day10
{
[[maybe_unused]] constexpr auto trace = diagnostic::makeTracer<false>();

using State = ankerl::svector<grid::Position, 5>;

constexpr grid::Position terminal{-1, -1};

struct Region : grid::CharGrid
{
    [[nodiscard]] constexpr bool isOpen(grid::Position position) const
    {
        return valueOr(position, '#') != '#';
    }

    [[nodiscard]] constexpr bool isShelter(grid::Position position) const
    {
        return valueOr(position, '#') == 'S';
    }

    [[nodiscard]] constexpr State move(State state, grid::Direction direction) const
    {
        for (auto& position : state)
        {
            if (position == terminal)
                continue;
            auto newPosition = position + direction;
            if (isOpen(newPosition))
                position = newPosition;
            if (isShelter(position))
                position = terminal;
        }

        return state;
    }

    /// Steps from every tile to the nearest shelter, ignoring other robots;
    /// -1 where no shelter is reachable. One BFS started from all shelters.
    [[nodiscard]] constexpr grid::Grid<std::int64_t> distancesToShelter() const
    {
        grid::Grid<std::int64_t> distances(dimensions(), -1);
        std::queue<grid::Position> queue;
        for (auto shelter : findAll('S'))
        {
            distances[shelter] = 0;
            queue.push(shelter);
        }

        while (not std::empty(queue))
        {
            auto position = queue.front();
            queue.pop();
            for (auto dir : grid::directions)
            {
                auto next = position + dir;
                if (isOpen(next) && distances[next] < 0)
                {
                    distances[next] = distances[position] + 1;
                    queue.push(next);
                }
            }
        }
        return distances;
    }
};


constexpr std::int64_t solve1(Region puzzle)
{
    // Robots are isolated, so each one's own nearest shelter is its path.
    const auto distances = puzzle.distancesToShelter();
    return algorithm::sum(  //
        puzzle.findAll('@')
        | std::views::transform(
            [&](grid::Position robot)
            {
                assert(distances[robot] >= 0 && "robot can't reach a shelter");
                return distances[robot];
            }));
}

// bfs idea was right, but appeared to be too slow. Switched to A*
constexpr std::int64_t solve2(Region puzzle)
{
    const auto distances = puzzle.distancesToShelter();
    auto estimate = [&](const State& state)
    {
        std::int64_t result = 0;
        for (auto position : state)
        {
            if (position != terminal)
                result = std::max(result, distances[position]);
        }
        return result;
    };

    // Priority = distance + estimate. Each step adds 1 to the distance and
    // changes the estimate by -1, 0 or +1, so the priority never drops and
    // grows by at most 2: three buckets indexed by priority % 3 replace a
    // priority queue. A bucket holds only states; the distance is the
    // priority minus the estimate. The back of a bucket is the deepest state.
    std::array<std::vector<State>, 3> buckets;
    ankerl::unordered_dense::map<State, std::int64_t, hashing::Hash> best;

    auto start = puzzle.findAll('@') | std::ranges::to<State>();
    assert(std::ranges::all_of(start,
                               [&](auto robot) { return distances[robot] >= 0; })
           && "a robot can't reach any shelter");
    auto first = estimate(start);
    best.emplace(start, 0);
    buckets[first % 3].push_back(std::move(start));

    for (auto priority = first; not std::ranges::all_of(buckets, std::ranges::empty);
         ++priority)
    {
        for (auto& bucket = buckets[priority % 3]; not std::empty(bucket);)
        {
            auto state = std::move(bucket.back());
            bucket.pop_back();

            auto remaining = estimate(state);
            if (remaining == 0)  // every robot is in a shelter
                return priority;

            auto distance = priority - remaining;
            if (distance > best.at(state))  // already reached it in fewer steps
                continue;

            for (auto dir : grid::directions)
            {
                auto next = puzzle.move(state, dir);
                auto [it, inserted] = best.try_emplace(next, distance + 1);
                if (not inserted && it->second <= distance + 1)
                    continue;
                it->second = distance + 1;

                auto nextPriority = distance + 1 + estimate(next);
                assert(priority <= nextPriority && nextPriority <= priority + 2);
                buckets[nextPriority % 3].push_back(std::move(next));
            }
        }
    }
    std::unreachable();
}


[[maybe_unused]] constexpr std::string_view test1 = R"(
###################
#@#...#@....#@....#
#.#.#.#.###.#.#####
#...#.#.#.#.#.#...#
#.#####.#.#.#.#.#.#
#....S#...#S#...#S#
###################
)";

[[maybe_unused]] constexpr std::string_view test2 = R"(
#########################
#@..#.#@....#@..#.#@....#
#.###.#.#####.#.#.#####.#
#.....#.#...#.#.#.#.#...#
#####.#.#.###.###.#.#.###
#....S#....S#....S#....S#
#########################
)";

[[maybe_unused]] constexpr std::string_view test3 = R"(
#########################
#@..#...#@....#.#@......#
#.#.#.#.#.#####.#.#.#####
#.#...#.#.#.....#.#.....#
#.#######.#.###.#.#####.#
#...#...#.#...#.#.#...#.#
#.#.#.###.###.#.#.###.#.#
#.#....S#.....#S#...#..S#
#########################
)";
// No static_assert: ankerl containers aren't constexpr, so the examples are
// checked at the start of main.
}  // namespace aoc2026::day10

int main(int argc, char* argv[])
{
    using namespace aoc2026;
    using namespace aoc2026::day10;
    namespace rv = std::views;

    assert(solve1(Region{{text::lines(test1)}}) == 28);
    assert(solve1(Region{{text::lines(test2)}}) == 36);
    assert(solve1(Region{{text::lines(test3)}}) == 48);
    // Part II text has no example answers; these come from an independent
    // Python BFS/A* with the same rules (a robot stops at the first shelter).
    assert(solve2(Region{{text::lines(test1)}}) == 21);
    assert(solve2(Region{{text::lines(test2)}}) == 16);
    assert(solve2(Region{{text::lines(test3)}}) == 33);

    const auto input = text::readFile(argc > 1 ? argv[1] : AOC_INPUT);
    const auto lines = text::lines(input);
    auto blocks = lines | rv::split(std::string_view{})
                  | rv::filter([](auto r) { return not std::ranges::empty(r); })
                  | rv::transform([](auto r) { return Region{std::span(r)}; });
    time::Stopwatch stopwatch;
    fmt::println("day10.1: {}", algorithm::product(blocks | rv::transform(solve1)));
    fmt::println("day10.2: {}", algorithm::product(blocks | rv::transform(solve2)));
    fmt::println("elapsed: {}", stopwatch.elapsed<time::Microseconds>());
    return 0;
}
