module;

#include <cassert>  // macros are not exported by modules
#include <version>  // feature-test macros, same reason

export module aoc:numeric;

import std;

export namespace aoc2026::numerics
{
constexpr auto countDigits(std::integral auto number)
{
    if (number == 0)
        return 1;
    int count = 0;
    while (number != 0)
    {
        number /= 10;
        ++count;
    }
    return count;
}

static_assert(countDigits(0) == 1);
static_assert(countDigits(5) == 1);
static_assert(countDigits(10) == 2);
static_assert(countDigits(999) == 3);
static_assert(countDigits(1000) == 4);
static_assert(countDigits(-1000) == 4);

constexpr auto takeRightDigits(std::integral auto number, int digits)
{
    assert(digits >= 0 && "digits must be non-negative");
    assert(
        digits <= countDigits(number)
        && "digits must be less than or equal to number of digits in number");
    auto factor = 1;
    for (int i = 0; i < digits; ++i)
        factor *= 10;
    return number % factor;
}
static_assert(takeRightDigits(12345, 1) == 5);
static_assert(takeRightDigits(12345, 2) == 45);
static_assert(takeRightDigits(12345, 3) == 345);
static_assert(takeRightDigits(12345, 5) == 12345);

constexpr auto takeLeftDigits(std::integral auto number, int digits)
{
    assert(digits >= 0 && "digits must be non-negative");
    assert(
        digits <= countDigits(number)
        && "digits must be less than or equal to number of digits in number");
    auto totalDigits = countDigits(number);
    auto factor = 1;
    for (int i = 0; i < totalDigits - digits; ++i)
        factor *= 10;
    return number / factor;
}
static_assert(takeLeftDigits(12345, 1) == 1);
static_assert(takeLeftDigits(12345, 2) == 12);
static_assert(takeLeftDigits(12345, 3) == 123);
static_assert(takeLeftDigits(12345, 5) == 12345);

constexpr auto isOdd(std::integral auto number)
{
    return (number % 2) != 0;
}
static_assert(isOdd(1));
static_assert(not isOdd(2));
static_assert(isOdd(999));
static_assert(not isOdd(1000));
static_assert(not isOdd(0));

template <std::integral T>
constexpr T pow10(int exp)
{
    assert(exp >= 0 && "exponent must be non-negative");
    T result = 1;
    for (int i = 0; i < exp; ++i)
        result *= 10;
    return result;
}
static_assert(pow10<std::int64_t>(0) == 1);
static_assert(pow10<std::int64_t>(1) == 10);
static_assert(pow10<std::int64_t>(5) == 100000);

/**
 * Writes the number in octal and reads those digits back as decimal:
 * 123 is 0o173, so toOctal(123) == 173. Negative numbers keep their sign.
 */
constexpr auto toOctal(std::integral auto number)
{
    decltype(number) result = 0;
    for (decltype(number) place = 1; number != 0; number /= 8, place *= 10)
        result += (number % 8) * place;
    return result;
}
static_assert(toOctal(0) == 0);
static_assert(toOctal(7) == 7);
static_assert(toOctal(8) == 10);
static_assert(toOctal(123) == 173);
static_assert(toOctal(173) == 255);
static_assert(toOctal(-8) == -10);
static_assert(toOctal(std::int64_t{0777}) == 777);

/**
 * Replaces every decimal digit `from` with `to`: replaceDigit(101, 1, 8) == 808.
 * Leading zeros produced by the replacement disappear: replaceDigit(101, 1, 0) == 0.
 */
constexpr auto replaceDigit(std::integral auto number,
                            std::integral auto from,
                            std::integral auto to)
{
    assert(0 <= from && from <= 9 && 0 <= to && to <= 9 && "from and to must be digits");
    using T = decltype(number);
    const auto fromDigit = static_cast<T>(from);
    const auto toDigit = static_cast<T>(to);
    const T sign = number < 0 ? -1 : 1;
    T result = 0;
    T place = 1;
    do
    {
        auto digit = number % 10 * sign;
        result += (digit == fromDigit ? toDigit : digit) * place;
        number /= 10;
        place *= 10;
    } while (number != 0);
    return result * sign;
}
static_assert(replaceDigit(101, 1, 8) == 808);
static_assert(replaceDigit(123, 4, 9) == 123);
static_assert(replaceDigit(0, 0, 5) == 5);
static_assert(replaceDigit(101, 1, 0) == 0);
static_assert(replaceDigit(1001, 0, 7) == 1771);
static_assert(replaceDigit(-191, 9, 2) == -121);
static_assert(replaceDigit(std::int64_t{9'999'999'999}, 9, 1) == 1'111'111'111);
static_assert(replaceDigit(std::int64_t{101}, std::int64_t{1}, std::int64_t{8}) == 808);
static_assert(replaceDigit(101u, 1, 8) == 808u);

/**
 * Floor of the square root of a non-negative integer, exact for every value
 * (no round trip through double): isqrt(15) == 3, isqrt(16) == 4.
 */
constexpr auto isqrt(std::integral auto number)
{
    using T = decltype(number);
    assert(number >= 0 && "number must be non-negative");
    if (number < 2)
        return number;
    T root = static_cast<T>(number / 2 + 1);  // >= isqrt(number), and no overflow below
    T next = static_cast<T>((root + number / root) / 2);
    while (next < root)
    {
        root = next;
        next = static_cast<T>((root + number / root) / 2);
    }
    return root;
}
static_assert(isqrt(0) == 0);
static_assert(isqrt(1) == 1);
static_assert(isqrt(3) == 1);
static_assert(isqrt(4) == 2);
static_assert(isqrt(15) == 3);
static_assert(isqrt(16) == 4);
static_assert(isqrt(std::int64_t{999'999'999'999}) == 999'999);
static_assert(isqrt(std::int64_t{1'000'000'000'000}) == 1'000'000);
static_assert(isqrt(std::numeric_limits<std::int64_t>::max()) == 3'037'000'499);
static_assert(isqrt(std::numeric_limits<std::uint64_t>::max()) == 4'294'967'295u);

namespace detail
{
/**
 * x - c * c without the rounding of c * c: the product is split exactly
 * (Dekker/Veltkamp), so the sign and size of the residual can be trusted.
 */
template <std::floating_point T>
constexpr T sqrtResidual(T c, T x)
{
    constexpr T splitter = T(1ull << ((std::numeric_limits<T>::digits + 1) / 2)) + 1;
    const T product = c * c;
    const T t = splitter * c;
    const T hi = t - (t - c);
    const T lo = c - hi;
    const T error = ((hi * hi - product) + 2 * hi * lo) + lo * lo;  // c*c == product + error
    return (x - product) - error;
}

/**
 * Correctly rounded square root in constant expressions, matching std::sqrt
 * bit for bit. Scales into [1, 4) by powers of 4 (exact), runs Newton from
 * above, then picks the closest of the result and its two neighbours.
 */
template <std::floating_point T>
constexpr T constexprSqrt(T number)
{
    using Limits = std::numeric_limits<T>;
    if (number != number || number < 0)
        return Limits::quiet_NaN();
    if (number == 0 || number == Limits::infinity())
        return number;  // keeps the sign of -0.0

    T scale = 1;
    for (; number < 1; number *= 4)
        scale /= 2;
    for (; number >= 4; number /= 4)
        scale *= 2;

    T root = number;  // >= sqrt(number) in [1, 4)
    for (T next = (root + number / root) / 2; next < root; next = (root + number / root) / 2)
        root = next;

    // root is in [1, 2], where neighbours are one epsilon apart
    auto error = [number](T candidate)  // std::abs(double) is not constexpr in libc++ 23
    {
        const T residual = sqrtResidual(candidate, number);
        return residual < 0 ? -residual : residual;
    };
    T best = root;
    for (T candidate : {root - Limits::epsilon(), root + Limits::epsilon()})
    {
        if (error(candidate) < error(best))
            best = candidate;
    }
    return best * scale;
}
}  // namespace detail

/**
 * std::sqrt that also works in constant expressions. C++26 makes std::sqrt
 * constexpr (P1383, __cpp_lib_constexpr_cmath >= 202306L); until the library
 * has it, compile time uses detail::constexprSqrt (same results, correctly
 * rounded) and run time calls std::sqrt.
 */
constexpr auto sqrt(std::floating_point auto number)
{
#if defined(__cpp_lib_constexpr_cmath) && __cpp_lib_constexpr_cmath >= 202306L
    return std::sqrt(number);
#else
    if consteval
    {
        return detail::constexprSqrt(number);
    }
    else
    {
        return std::sqrt(number);
    }
#endif
}
static_assert(sqrt(0.0) == 0.0);
static_assert(sqrt(1.0) == 1.0);
static_assert(sqrt(16.0) == 4.0);
static_assert(sqrt(0.25) == 0.5);
static_assert(sqrt(2.0) == 1.4142135623730951);
static_assert(sqrt(2.0f) == 1.4142135f);
static_assert(sqrt(1e300) == 1e150);
static_assert(sqrt(std::numeric_limits<double>::infinity())
              == std::numeric_limits<double>::infinity());
static_assert(sqrt(-1.0) != sqrt(-1.0));  // NaN
static_assert(sqrt(std::numeric_limits<double>::denorm_min()) == 2.2227587494850775e-162);
static_assert(sqrt(std::numeric_limits<double>::max()) == 1.3407807929942596e154);
static_assert(sqrt(1.4285714285714286) == 1.1952286093343936);  // plain Newton is 1 ulp high
}  // namespace aoc2026::numerics
