export module aoc:geometry2d;

import std;
import :hash;

export namespace aoc2026::geometry2d
{
struct Point
{
    std::int64_t x;
    std::int64_t y;

    constexpr bool operator==(const Point&) const = default;
};

constexpr auto format_as(const Point& point)
{
    return std::tie(point.x, point.y);
}

struct Box
{
    Point lo;
    Point hi;
};

constexpr auto orderPoints(Point p1, Point p2)
{
    auto [left, right] = std::minmax(p1.x, p2.x);
    auto [bottom, top] = std::minmax(p1.y, p2.y);
    return Box{Point{left, bottom}, Point{right, top}};
}

constexpr auto area(Point p1, Point p2)
{
    auto [lo, hi] = orderPoints(p1, p2);
    return (hi.x - lo.x + 1) * (hi.y - lo.y + 1);
}

constexpr auto area(const Box& box)
{
    return (box.hi.x - box.lo.x + 1) * (box.hi.y - box.lo.y + 1);
}

/**
 * Moves the point by an offset given as a (dx, dy) point: shift({1, 2}, {10, -5}) == {11, -3}.
 */
constexpr Point shift(Point point, Point offset)
{
    return {.x = point.x + offset.x, .y = point.y + offset.y};
}
static_assert(shift({1, 2}, {10, -5}) == Point{11, -3});
static_assert(shift({1, 2}, {0, 0}) == Point{1, 2});

/**
 * The point halfway between a and b. Uses std::midpoint per coordinate, so an odd
 * distance rounds towards a: middle({0, 0}, {3, -3}) == {1, -1}.
 */
constexpr Point middle(Point a, Point b)
{
    return {.x = std::midpoint(a.x, b.x), .y = std::midpoint(a.y, b.y)};
}
static_assert(middle({10379, 13888}, {10623, 13546}) == Point{10501, 13717});
static_assert(middle({0, 0}, {3, -3}) == Point{1, -1});
static_assert(middle({3, -3}, {0, 0}) == Point{2, -2});
}  // namespace aoc2026::geometry2d

template <>
struct std::hash<aoc2026::geometry2d::Point>
{
    std::size_t operator()(const aoc2026::geometry2d::Point& point) const noexcept
    {
        return aoc2026::hashing::hash(point.x, point.y);
    }
};
