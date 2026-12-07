#include <ctre.hpp>
#include <cassert>

import std;
import fmt;
import aoc;

namespace aoc2026::day05
{
[[maybe_unused]] constexpr auto trace = diagnostic::makeTracer<false>();

struct Backspace
{
    constexpr bool operator==(const Backspace&) const = default;
};
struct Octal
{
    constexpr bool operator==(const Octal&) const = default;
};
struct Number
{
    std::int64_t number;
    constexpr bool operator==(const Number&) const = default;
};
struct Multiplication
{
    std::int64_t number;
    constexpr bool operator==(const Multiplication&) const = default;
};
struct Division
{
    std::int64_t number;
    constexpr bool operator==(const Division&) const = default;
};
struct Replace
{
    std::int64_t from;
    std::int64_t to;
    constexpr bool operator==(const Replace&) const = default;
};
using Button =
    std::variant<Backspace, Octal, Number, Multiplication, Division, Replace>;

constexpr std::vector<Button> parse(std::string_view text)
{
    constexpr ctll::fixed_string pattern =
        R"(\[(?:(?<n>\d+)|\*(?<mul>\d+)|/(?<div>\d+)|(?<from>\d+)->(?<to>\d+)|(?<oct>oct)|bksp)\])";
    using I = std::int64_t;
    std::vector<Button> buttons;
    for (auto m : ctre::search_all<pattern>(text))
    {
        if (auto g = m.get<"n">())
            buttons.emplace_back(Number{.number = g.to_number<I>()});
        else if (auto g = m.get<"mul">())
            buttons.emplace_back(Multiplication{.number = g.to_number<I>()});
        else if (auto g = m.get<"div">())
            buttons.emplace_back(Division{.number = g.to_number<I>()});
        else if (m.get<"from">())
            buttons.emplace_back(Replace{.from = m.get<"from">().to_number<I>(),
                                         .to = m.get<"to">().to_number<I>()});
        else if (m.get<"oct">())
            buttons.emplace_back(Octal{});
        else
            buttons.emplace_back(Backspace{});
    }
    return buttons;
}

static_assert(parse("[9] [*9] [/2] [1->9] [oct] [bksp]")
              == std::vector<Button>{Number{9},
                                     Multiplication{9},
                                     Division{2},
                                     Replace{1, 9},
                                     Octal{},
                                     Backspace{}});

constexpr std::int64_t press(std::int64_t value, const Button& button)
{
    return std::visit(  //
        functional::Overloaded{
            [value](Backspace) { return value / 10; },
            [value](Octal) { return numerics::toOctal(value); },
            // appends the digits; on 0 that replaces it
            [value](Number n) { return value * 10 + n.number; },
            [value](Multiplication m) { return value * m.number; },
            [value](Division d) { return value / d.number; },
            [value](Replace r)
            { return numerics::replaceDigit(value, r.from, r.to); },
        },
        button);
}

static_assert(press(0, Number{3}) == 3);
static_assert(press(3, Number{3}) == 33);
static_assert(press(118, Division{7}) == 16);
static_assert(press(101, Replace{1, 8}) == 808);
static_assert(press(0, Replace{0, 8}) == 8);
static_assert(press(123, Octal{}) == 173);
static_assert(press(26, Backspace{}) == 2);
static_assert(press(0, Backspace{}) == 0);

constexpr std::int64_t solve1(std::string_view text)
{
    const auto buttons = parse(text);
    std::set<std::int64_t> reachable{0};
    for (int presses = 0; presses < 3; ++presses)
    {
        auto next = reachable;  // keep what is already reachable
        for (const auto& button : buttons)
            for (auto value : reachable)
                next.insert(press(value, button));
        reachable = std::move(next);
    }
    return algorithm::sum(reachable);
}

constexpr std::int64_t solve2(std::string_view text)
{
    constexpr std::int64_t limit = 10'000;  // the screen shows at most four digits
    const auto buttons = parse(text);
    std::vector<bool> visited(limit);
    visited[0] = true;
    std::vector<std::int64_t> toVisit{0};  // values whose presses aren't explored yet
    std::int64_t sum = 0;
    while (not toVisit.empty())
    {
        const auto value = toVisit.back();
        toVisit.pop_back();
        sum += value;
        for (const auto& button : buttons)
        {
            const auto next = press(value, button);
            if (next >= limit || visited[next])
                continue;
            visited[next] = true;
            toVisit.push_back(next);
        }
    }
    return sum;
}

constexpr std::string_view example = "[9] [*9] [/2] [1->9] [oct] [bksp]";
static_assert(solve1(example) == 4268);
static_assert(solve2(example) == 35332647);  // const evaluation is slow

}  // namespace aoc2026::day05

int main(int argc, char* argv[])
{
    using namespace aoc2026;
    using namespace aoc2026::day05;
    const auto input = text::readFile(argc > 1 ? argv[1] : AOC_INPUT);

    time::Stopwatch stopwatch;
    fmt::println("day05.1: {}", solve1(input));
    fmt::println("day05.2: {}", solve2(input));
    fmt::println("elapsed: {}", stopwatch.elapsed<time::Microseconds>());
    return 0;
}
