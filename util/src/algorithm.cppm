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
}  // namespace aoc2026::algorithm
