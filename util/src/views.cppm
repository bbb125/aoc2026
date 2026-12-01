export module aoc:views;

import std;

export namespace aoc2026::views
{
template <std::integral I>
constexpr auto upperTriangle(I n)
{
    namespace rv = std::views;
    return rv::iota(I{}, n)
           | rv::transform(
               [n](auto i)
               {
                   auto inner =
                       rv::iota(i + 1, n)
                       | rv::transform([i](I j) { return std::pair{i, j}; });
                   return inner;  // prvalue view (safe)
               })
           | rv::join;
}

/**
 * Two-range cartesian product yielding pairs, a stand-in for
 * std::views::cartesian_product which libc++ 23 does not have yet.
 * The second range is iterated once per element of the first, so it has to
 * be a forward range.
 */
inline constexpr auto product =
    []<std::ranges::viewable_range A, std::ranges::viewable_range B>(A&& a, B&& b)
    requires std::ranges::forward_range<B>
{
    namespace rv = std::views;
    return rv::all(std::forward<A>(a))
           | rv::transform(
               [inner = rv::all(std::forward<B>(b))](auto x)
               {
                   return inner
                          | rv::transform([x](auto y) { return std::pair{x, y}; });
               })
           | rv::join;
};
static_assert(std::ranges::distance(product(std::views::iota(0, 3),
                                            std::views::iota(0, 4)))
              == 12);

/**
 * All (row, col) pairs of a rows x cols grid, row-major.
 */
template <std::integral I>
constexpr auto grid(I rows, I cols)
{
    return product(std::views::iota(I{}, rows), std::views::iota(I{}, cols));
}

inline constexpr auto notEmpty = std::views::filter(
    [](const auto& container) noexcept { return not std::empty(container); });
}  // namespace aoc2026::views
