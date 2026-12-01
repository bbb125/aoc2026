export module aoc:iterator;

import std;

export namespace aoc2026::iterator
{
constexpr auto nth(auto& container, std::size_t n)
{
    return std::next(std::begin(container), n);
}
}  // namespace aoc2026::iterator
