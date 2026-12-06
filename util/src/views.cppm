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

namespace detail
{
struct Chunk
{
    template <std::ranges::viewable_range R>
        requires std::ranges::random_access_range<R> && std::ranges::sized_range<R>
    constexpr auto operator()(R&& range, std::integral auto n) const
    {
        namespace rv = std::views;
        using Diff = std::ranges::range_difference_t<R>;
        auto size = static_cast<Diff>(std::ranges::size(range));  // not const: always captured
        auto step = static_cast<Diff>(n);
        return rv::iota(Diff{}, (size + step - 1) / step)
               | rv::transform(
                   [base = rv::all(std::forward<R>(range)), step, size](Diff i)
                   {
                       auto first = std::ranges::begin(base) + i * step;
                       return std::ranges::subrange(first,
                                                    first + std::min(step, size - i * step));
                   });
    }

    template <std::integral N>
    struct Closure : std::ranges::range_adaptor_closure<Closure<N>>
    {
        N n;

        template <std::ranges::viewable_range R>
        constexpr auto operator()(R&& range) const
        {
            return Chunk{}(std::forward<R>(range), n);
        }
    };

    template <std::integral N>
    constexpr auto operator()(N n) const
    {
        return Closure<N>{{}, n};
    }
};
}  // namespace detail

/**
 * Splits a range into consecutive subranges of n elements; the last one is
 * shorter if the size isn't a multiple of n. A stand-in for std::views::chunk,
 * which libc++ 23 does not have yet. Same call forms: `r | chunk(n)` and
 * `chunk(r, n)`. Unlike the std one it needs a sized random-access range
 * (vector, array, span, string_view, iota, transform over those).
 */
inline constexpr detail::Chunk chunk{};

static_assert(
    []
    {
        constexpr std::array a{1, 2, 3, 4, 5};
        auto c = a | chunk(2);
        return std::ranges::distance(c) == 3
               && std::ranges::equal(c[0], std::array{1, 2})
               && std::ranges::equal(c[2], std::array{5});
    }());
static_assert(std::ranges::distance(chunk(std::string_view("abcdef"), 3)) == 2);
static_assert(std::ranges::empty(std::views::iota(0, 0) | chunk(4)));

inline constexpr auto notEmpty = std::views::filter(
    [](const auto& container) noexcept { return not std::empty(container); });
}  // namespace aoc2026::views
