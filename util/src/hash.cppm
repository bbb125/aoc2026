// Hashing in the spirit of boost::hash. hashing::hash(x) picks by concept:
// std::hash if x has one, else a range of hashable elements (vector, svector,
// array, nested ranges), else a tuple-like (pair, tuple), recursively.
// hashing::Hash is the same as a hash type for containers whose keys std::hash
// does not cover:
//     ankerl::unordered_dense::map<std::vector<int>, int, hashing::Hash> seen;
// Not constexpr, because std::hash is not.
export module aoc:hash;

import std;

export namespace aoc2026::hashing
{
namespace detail
{
/// boost 1.81+ hash_mix for 64 bits (xmxmx), so combined seeds are well mixed.
constexpr std::uint64_t mix(std::uint64_t x)
{
    constexpr std::uint64_t m = 0xE9846AF9B1A615D;
    x ^= x >> 32;
    x *= m;
    x ^= x >> 32;
    x *= m;
    x ^= x >> 28;
    return x;
}
}  // namespace detail

template <typename T>
concept StdHashable = requires(const T& value) {
    { std::hash<T>{}(value) } -> std::convertible_to<std::size_t>;
};

template <typename T>
concept HashableRange = std::ranges::input_range<const T> && not StdHashable<T>;

template <typename T>
concept HashableTuple = requires { std::tuple_size<T>::value; } && not StdHashable<T>
                        && not std::ranges::input_range<const T>;

// Declared first so the definitions below find each other for nested types
// (std types don't bring this namespace in through ADL).
template <StdHashable T>
std::size_t hash(const T& value);
template <HashableRange R>
std::size_t hash(const R& range);
template <HashableTuple T>
std::size_t hash(const T& tuple);
template <typename A, typename B, typename... Rest>
std::size_t hash(const A& first, const B& second, const Rest&... rest);

/// boost::hash_combine: folds the hash of `value` into `seed`.
template <typename T>
void combine(std::size_t& seed, const T& value)
{
    seed = detail::mix(seed + 0x9E3779B9 + hashing::hash(value));
}

template <StdHashable T>
std::size_t hash(const T& value)
{
    return std::hash<T>{}(value);
}

/// Like boost::hash_range: order matters, so {1, 2} and {2, 1} differ.
template <HashableRange R>
std::size_t hash(const R& range)
{
    std::size_t seed = 0;
    for (const auto& element : range)
        combine(seed, element);
    return seed;
}

template <HashableTuple T>
std::size_t hash(const T& tuple)
{
    return std::apply(
        [](const auto&... elements)
        {
            std::size_t seed = 0;
            (combine(seed, elements), ...);
            return seed;
        },
        tuple);
}

/// Several values, e.g. for a std::hash specialization of a small struct:
/// return hashing::hash(point.x, point.y);
template <typename A, typename B, typename... Rest>
std::size_t hash(const A& first, const B& second, const Rest&... rest)
{
    return hashing::hash(std::tie(first, second, rest...));
}

struct Hash
{
    template <typename T>
        requires requires(const T& value) { hashing::hash(value); }
    std::size_t operator()(const T& value) const
    {
        return hashing::hash(value);
    }
};

static_assert(StdHashable<std::string> && StdHashable<int>);
static_assert(HashableRange<std::vector<int>> && HashableRange<std::array<int, 2>>);
static_assert(not HashableRange<std::string>);  // has std::hash, which wins
static_assert(HashableTuple<std::pair<int, int>> && not HashableTuple<std::array<int, 2>>);
static_assert(std::invocable<Hash, std::vector<std::pair<int, std::string>>>);
static_assert(std::invocable<Hash, std::tuple<int, std::vector<std::string>, char>>);
static_assert(not std::invocable<Hash, std::monostate*(int)>);  // no overload fits
static_assert(detail::mix(0) == 0 && detail::mix(1) != 1);
}  // namespace aoc2026::hashing
