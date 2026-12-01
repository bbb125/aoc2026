// Input helpers. lines() and toNumber() are constexpr, so the same parsing
// code runs on the example inside static_assert and on the real input.
export module aoc:text;

import std;

export namespace aoc2026::text
{
/**
 * Splits text into lines. A trailing newline does not produce an empty last
 * line. The views point into `text`, so it must outlive the result.
 */
constexpr std::vector<std::string_view> lines(std::string_view text)
{
    // Not views::split: CLion's constant evaluator can't follow libc++'s
    // split_view and flags every static_assert that uses lines().
    std::vector<std::string_view> result;
    while (not text.empty())
    {
        const auto eol = text.find('\n');
        result.push_back(text.substr(0, eol));
        if (eol == std::string_view::npos)
            break;
        text.remove_prefix(eol + 1);
    }
    return result;
}
static_assert(lines("").empty());
static_assert(lines("a\nbc\n") == std::vector<std::string_view>{"a", "bc"});
static_assert(lines("a\n\nb") == std::vector<std::string_view>{"a", "", "b"});
static_assert(lines("a\n\n") == std::vector<std::string_view>{"a", ""});
static_assert(lines("\n") == std::vector<std::string_view>{""});

/**
 * Parses the whole string as a number, terminates on garbage.
 */
template <typename T = std::int64_t>
constexpr T toNumber(std::string_view text)
{
    T value{};
    auto [ptr, ec] = std::from_chars(text.data(), text.data() + text.size(), value);
    if (ec != std::errc{} || ptr != text.data() + text.size())
        throw std::invalid_argument("not a number");
    return value;
}
static_assert(toNumber("42") == 42);
static_assert(toNumber("-7") == -7);

std::string readFile(const std::filesystem::path& path)
{
    std::ifstream file(path);
    if (not file)
        throw std::runtime_error(std::format("cannot open {}", path.string()));
    return {std::istreambuf_iterator<char>(file), {}};
}
}  // namespace aoc2026::text
