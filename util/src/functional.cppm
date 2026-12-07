export module aoc:functional;

import std;

export namespace aoc2026::functional
{
inline constexpr auto constant = []<typename T>(T&& value)
{
    return [value = std::forward<T>(value)](auto&&...) -> decltype(auto)
    {
        using Type = std::remove_cvref_t<T>;

        if constexpr (std::is_fundamental_v<Type> || std::is_pointer_v<Type>
                      || std::is_enum_v<Type>)
        {
            return value;
        }
        else
            return (value);  // braces allow compiler to deduce return type as reference
    };
};


namespace detail
{
// Overload selector
template <typename... Args>
struct selector
{
    template <typename R, typename C>
    constexpr auto operator()(R (C::*func)(Args...) const) const -> decltype(func)
    {
        return func;
    }

    template <typename R, typename C>
    constexpr auto operator()(R (C::*func)(Args...)) const -> decltype(func)
    {
        return func;
    }

    template <typename R>
    constexpr auto operator()(R (*func)(Args...)) const -> decltype(func)
    {
        return func;
    }
};
}  // namespace detail

/**
 * A helper that selects a specified overload of a function to pass as a parameter
 * or store.
 * Implemented as a less verbose and more expressive alternative to static_cast.
 * Works on both class members and standalone functions.
 * @example
 * // without helper
 * std::ranges::transform(input, output, static_cast<std::string(*)(int)>(&std::to_string));
 * // with helper
 * std::ranges::transform(input, output, functional::select<int>(&std::to_string));
 */
template <typename... Args>
inline constexpr detail::selector<Args...> select{};

template <std::size_t I>
inline constexpr auto selectIth = [](auto&& arg)
{
    return std::get<I>(std::forward<decltype(arg)>(arg));
};

/**
 * Adapts a function of N arguments to take one tuple-like argument (pair,
 * tuple, array), the element type of views::grid() and views::product().
 * @example
 * views::grid(rows, cols) | std::views::filter(functional::unpack(isWall))
 */
inline constexpr auto unpack = []<typename F>(F&& func)
{
    return [func = std::forward<F>(func)](auto&& tuple) -> decltype(auto)
    {
        return std::apply(func, std::forward<decltype(tuple)>(tuple));
    };
};
static_assert(unpack(std::plus{})(std::pair{2, 3}) == 5);
static_assert(unpack([](int a, int b, int c) { return a * b * c; })(std::tuple{2, 3, 4})
              == 24);
static_assert(std::ranges::count_if(std::array{std::pair{1, 2}, std::pair{3, 3}},
                                    unpack(std::equal_to{}))
              == 1);

/**
 * Combines lambdas into one overload set, mainly for std::visit.
 * @example
 * std::visit(functional::Overloaded{[](Number n) { ... }, [](Octal) { ... }}, op);
 */
template <typename... Fs>
struct Overloaded : Fs...
{
    using Fs::operator()...;
};
static_assert(std::visit(Overloaded{[](int i) { return i * 2; },
                                    [](char) { return -1; }},
                         std::variant<int, char>{21})
              == 42);
static_assert(std::visit(Overloaded{[](int) { return 0; }, [](auto) { return 1; }},
                         std::variant<int, char>{'x'})
              == 1);
}  // namespace aoc2026::functional
