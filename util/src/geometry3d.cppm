export module aoc:geometry3d;

import std;
import :hash;

export namespace aoc2026::geometry3d
{
struct Point
{
    std::int64_t x;
    std::int64_t y;
    std::int64_t z;

    constexpr bool operator==(const Point&) const = default;
};

constexpr auto format_as(const Point& point)
{
    return std::tie(point.x, point.y, point.z);
}

constexpr auto euclideanDistanceSquare(const Point& a, const Point& b)
{
    return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y)
           + (a.z - b.z) * (a.z - b.z);
}
static_assert(euclideanDistanceSquare({0, 0, 0}, {0, 0, 0}) == 0);
static_assert(euclideanDistanceSquare({0, 0, 0}, {1, 1, 1}) == 3);
static_assert(euclideanDistanceSquare({1, 2, 3}, {4, 5, 6}) == 27);
}  // namespace aoc2026::geometry3d

template <>
struct std::hash<aoc2026::geometry3d::Point>
{
    std::size_t operator()(const aoc2026::geometry3d::Point& point) const noexcept
    {
        return aoc2026::hashing::hash(point.x, point.y, point.z);
    }
};
