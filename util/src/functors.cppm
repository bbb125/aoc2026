export module aoc:functors;

import std;

export namespace aoc2026::functors
{
inline constexpr auto empty = [](const auto& container) noexcept
{
    return std::empty(container);
};

inline constexpr auto size = [](const auto& container) noexcept
{
    return std::size(container);
};

inline constexpr auto ssize = [](const auto& container) noexcept
{
    return std::ssize(container);
};
}  // namespace aoc2026::functors
