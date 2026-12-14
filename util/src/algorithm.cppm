export module aoc:algorithm;

import std;

export namespace aoc2026::algorithm
{
template <std::ranges::input_range R>
constexpr auto sum(R&& rng, std::ranges::range_value_t<R> init = {})
{
    return std::ranges::fold_left(  //
        std::forward<R>(rng),
        init,
        std::plus<>{});
}

static_assert(sum(std::array{1, 2, 3}) == 6);

template <std::ranges::input_range R>
constexpr auto product(R&& rng, std::ranges::range_value_t<R> init = 1)
{
    return std::ranges::fold_left(  //
        std::forward<R>(rng),
        init,
        std::multiplies<>{});
}

static_assert(product(std::array{2, 3, 4}) == 24);
static_assert(product(std::array<int, 0>{}) == 1);
}  // namespace aoc2026::algorithm
