module;

#include <cassert>  // macros are not exported by modules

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
}  // namespace aoc2026::numerics
