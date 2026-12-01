export module aoc:trace;

import std;
import fmt;

export namespace aoc2026::diagnostic
{
/**
 * Simple tracing utility that can be enabled/disabled at compile time.
 * And constexpr friendly (does nothing in constant evaluated context).
 */
template <bool Enabled>
consteval auto makeTracer()
{
    return []<class... Args>(fmt::format_string<Args...> fmt, Args&&... args) constexpr
    {
        if constexpr (Enabled)
        {
            if !consteval
            {
                fmt::println(fmt, std::forward<Args>(args)...);
            }
        }
    };
}
}  // namespace aoc2026::diagnostic
