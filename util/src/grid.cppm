// Grid helpers: positions as {row, col} (row 0 is the first input line),
// offsets and directions, bounds, a read-only view over the puzzle lines and an
// owning Grid<T> for state (visited, distances, a grid that changes).
// Planar coordinates that are not text grids belong in geometry2d.
module;

#include <cassert>  // macros are not exported by modules

export module aoc:grid;

import std;
import :hash;
import :views;

export namespace aoc2026::grid
{
using Coordinate = std::int64_t;

struct Offset
{
    Coordinate row;
    Coordinate col;

    constexpr bool operator==(const Offset&) const = default;
};

constexpr Offset operator+(Offset a, Offset b)
{
    return {.row = a.row + b.row, .col = a.col + b.col};
}

constexpr Offset operator*(Offset offset, Coordinate scale)
{
    return {.row = offset.row * scale, .col = offset.col * scale};
}

constexpr Offset operator-(Offset offset)
{
    return {.row = -offset.row, .col = -offset.col};
}

struct Position
{
    Coordinate row;
    Coordinate col;

    constexpr auto operator<=>(const Position&) const = default;  // row-major, works in std::set

    constexpr Position& operator+=(Offset offset)
    {
        row += offset.row;
        col += offset.col;
        return *this;
    }

    constexpr Position& operator-=(Offset offset)
    {
        return *this += -offset;
    }
};

constexpr Position operator+(Position position, Offset offset)
{
    return position += offset;
}

constexpr Position operator-(Position position, Offset offset)
{
    return position -= offset;
}

constexpr Offset operator-(Position to, Position from)
{
    return {.row = to.row - from.row, .col = to.col - from.col};
}

constexpr auto format_as(const Position& position)
{
    return std::tie(position.row, position.col);
}

constexpr auto format_as(const Offset& offset)
{
    return std::tie(offset.row, offset.col);
}

constexpr Coordinate manhattan(Position a, Position b)
{
    auto abs = [](Coordinate value) { return value < 0 ? -value : value; };
    return abs(a.row - b.row) + abs(a.col - b.col);
}

inline constexpr Offset up{.row = -1, .col = 0};
inline constexpr Offset right{.row = 0, .col = 1};
inline constexpr Offset down{.row = 1, .col = 0};
inline constexpr Offset left{.row = 0, .col = -1};

/// Clockwise from up, in the same order as Direction.
inline constexpr std::array orthogonal{up, right, down, left};
/// Clockwise from up-right.
inline constexpr std::array diagonal{up + right, down + right, down + left, up + left};
/// Clockwise from up.
inline constexpr std::array allEight{
    up, up + right, right, down + right, down, down + left, left, up + left};

static_assert(Position{1, 1} + up == Position{0, 1});
static_assert(Position{1, 1} + right * 3 == Position{1, 4});
static_assert(Position{4, 2} - Position{1, 1} == Offset{3, 1});
static_assert(Position{0, 5} < Position{1, 0});
static_assert(manhattan({0, 0}, {-2, 3}) == 5);
static_assert(diagonal[0] == Offset{-1, 1});

/// Clockwise; usable as an index, e.g. visited[position][direction].
enum class Direction : std::uint8_t
{
    Up,
    Right,
    Down,
    Left,
};

inline constexpr std::array directions{
    Direction::Up, Direction::Right, Direction::Down, Direction::Left};

constexpr Offset offset(Direction direction)
{
    return orthogonal[std::to_underlying(direction)];
}

constexpr Position operator+(Position position, Direction direction)
{
    return position + offset(direction);
}

constexpr Direction turnRight(Direction direction)
{
    return static_cast<Direction>((std::to_underlying(direction) + 1) % 4);
}

constexpr Direction turnLeft(Direction direction)
{
    return static_cast<Direction>((std::to_underlying(direction) + 3) % 4);
}

constexpr Direction turnBack(Direction direction)
{
    return static_cast<Direction>((std::to_underlying(direction) + 2) % 4);
}

/// '^' 'v' '<' '>' or 'U' 'D' 'L' 'R'.
constexpr Direction fromChar(char ch)
{
    switch (ch)
    {
    case '^':
    case 'U':
        return Direction::Up;
    case '>':
    case 'R':
        return Direction::Right;
    case 'v':
    case 'D':
        return Direction::Down;
    case '<':
    case 'L':
        return Direction::Left;
    }
    assert(false && "not a direction character");
    std::unreachable();
}

static_assert(turnRight(Direction::Left) == Direction::Up);
static_assert(turnLeft(Direction::Up) == Direction::Left);
static_assert(turnBack(Direction::Right) == Direction::Left);
static_assert(Position{2, 2} + fromChar('<') == Position{2, 1});
static_assert(offset(fromChar('v')) == down);

/**
 * The positions next to `position`, no bounds check (sparse or unbounded
 * grids). Offsets are copied into the view, so a temporary array is fine.
 */
template <std::ranges::forward_range Offsets = decltype(orthogonal)>
constexpr auto neighbors(Position position, Offsets offsets = orthogonal)
{
    return std::views::all(std::move(offsets))
           | std::views::transform([position](Offset step) { return position + step; });
}

struct Dimensions
{
    Coordinate rows;
    Coordinate cols;

    constexpr bool operator==(const Dimensions&) const = default;

    constexpr bool contains(Position position) const
    {
        return 0 <= position.row && position.row < rows && 0 <= position.col
               && position.col < cols;
    }

    constexpr bool onBorder(Position position) const
    {
        return position.row == 0 || position.col == 0 || position.row == rows - 1
               || position.col == cols - 1;
    }

    constexpr Coordinate size() const { return rows * cols; }

    /// All positions, row-major.
    constexpr auto positions() const
    {
        return views::grid(rows, cols)
               | std::views::transform([](auto rowCol)
                                       { return Position{rowCol.first, rowCol.second}; });
    }

    /// The neighbors of `position` that are inside.
    template <std::ranges::forward_range Offsets = decltype(orthogonal)>
    constexpr auto neighbors(Position position, Offsets offsets = orthogonal) const
    {
        return grid::neighbors(position, std::move(offsets))
               | std::views::filter([*this](Position next) { return contains(next); });
    }
};

static_assert(Dimensions{3, 4}.contains({2, 3}));
static_assert(not Dimensions{3, 4}.contains({3, 0}));
static_assert(not Dimensions{3, 4}.contains({0, -1}));
static_assert(Dimensions{3, 4}.onBorder({1, 3}) && not Dimensions{3, 4}.onBorder({1, 1}));
static_assert(std::ranges::distance(Dimensions{3, 4}.positions()) == 12);
static_assert(*std::ranges::next(Dimensions{3, 4}.positions().begin(), 5) == Position{1, 1});
static_assert(std::ranges::distance(Dimensions{3, 4}.neighbors({0, 0})) == 2);
static_assert(std::ranges::distance(Dimensions{3, 4}.neighbors({1, 1}, allEight)) == 8);
static_assert(std::ranges::distance(neighbors({0, 0}, diagonal)) == 4);

namespace detail
{
/// A char, a string of chars (any of them) or a predicate, as a predicate on char.
template <typename Match>
constexpr auto charMatcher(Match match)
{
    if constexpr (std::same_as<Match, char>)
        return [match](char ch) { return ch == match; };
    else if constexpr (std::convertible_to<Match, std::string_view>)
        return [chars = std::string_view(match)](char ch) { return chars.contains(ch); };
    else
        return match;
}
}  // namespace detail

/**
 * Read-only view over the puzzle lines, no copy: the lines (and the text they
 * point into) must outlive it.
 */
struct CharGrid
{
    std::span<const std::string_view> lines;

    /// Rows from the number of lines, columns from the widest line, so a
    /// leading empty line (R"( followed by a newline) doesn't make it 0 wide.
    constexpr Dimensions dimensions() const
    {
        Coordinate cols = 0;
        for (auto line : lines)
            cols = std::max<Coordinate>(cols, std::ssize(line));
        return {.rows = std::ssize(lines), .cols = cols};
    }

    /// Checks the actual line, so ragged lines are fine.
    constexpr bool contains(Position position) const
    {
        return 0 <= position.row && position.row < std::ssize(lines) && 0 <= position.col
               && position.col < std::ssize(lines[position.row]);
    }

    constexpr char operator[](Position position) const
    {
        assert(contains(position) && "position outside the grid");
        return lines[position.row][position.col];
    }

    /// The char at `position`, or `outside` beyond the edge: grid.valueOr(next, '#').
    constexpr char valueOr(Position position, char outside) const
    {
        return contains(position) ? (*this)[position] : outside;
    }

    constexpr auto positions() const { return dimensions().positions(); }

    /// Positions whose char matches: a char ('S'), any of several ("SE"), or a predicate.
    /// A string's chars must outlive the view (a literal is fine).
    template <typename Match>
    constexpr auto findAll(Match match) const
    {
        return positions()
               | std::views::filter([grid = *this, matches = detail::charMatcher(match)](
                                        Position position)
                                    { return grid.contains(position) && matches(grid[position]); });
    }

    /// The first match in reading order.
    template <typename Match>
    constexpr std::optional<Position> find(Match match) const
    {
        auto found = findAll(match);
        if (auto it = found.begin(); it != found.end())
            return *it;
        return std::nullopt;
    }
};

/**
 * Owning row-major grid for state: Grid<bool> visited{chars.dimensions(), false}.
 */
template <typename T>
struct Grid
{
    Dimensions dims;
    std::vector<T> data;

    constexpr Grid(Dimensions dimensions, T value = T{})
        : dims(dimensions)
        , data(static_cast<std::size_t>(dimensions.size()), value)
    {
    }

    constexpr bool contains(Position position) const { return dims.contains(position); }

    constexpr decltype(auto) operator[](Position position)
    {
        return data[index(position)];
    }

    constexpr decltype(auto) operator[](Position position) const
    {
        return data[index(position)];
    }

    constexpr auto positions() const { return dims.positions(); }

private:
    constexpr std::size_t index(Position position) const
    {
        assert(contains(position) && "position outside the grid");
        return static_cast<std::size_t>(position.row * dims.cols + position.col);
    }
};

/**
 * Copies a CharGrid into a Grid, mapping each char (identity by default):
 * toGrid(chars, [](char ch) { return ch - '0'; }) for a height map.
 */
template <typename F = std::identity>
constexpr auto toGrid(const CharGrid& chars, F transform = {})
{
    using T = std::remove_cvref_t<std::invoke_result_t<F&, char>>;
    Grid<T> result{chars.dimensions()};
    for (auto position : chars.positions())
        result[position] = std::invoke(transform, chars[position]);
    return result;
}

static_assert(
    []
    {
        constexpr std::array<std::string_view, 3> lines{"S.#", ".#E", "..."};
        const CharGrid chars{lines};
        return chars.dimensions() == Dimensions{3, 3} && chars[{1, 2}] == 'E'
               && chars.valueOr({-1, 0}, '#') == '#' && chars.find('E') == Position{1, 2}
               && chars.find("ES") == Position{0, 0} && not chars.find('X')
               && std::ranges::distance(chars.findAll('#')) == 2
               && std::ranges::distance(chars.findAll([](char ch) { return ch != '.'; }))
                      == 4;
    }());

static_assert(
    []
    {
        // leading empty line and a short line, as text::lines gives for R"(\n...)"
        constexpr std::array<std::string_view, 3> lines{"", "#@#", "@."};
        const CharGrid chars{lines};
        return chars.dimensions() == Dimensions{3, 3}
               && std::ranges::equal(chars.findAll('@'),
                                     std::array{Position{1, 1}, Position{2, 0}});
    }());

static_assert(
    []
    {
        constexpr std::array<std::string_view, 2> lines{"12", "34"};
        auto heights = toGrid(CharGrid{lines}, [](char ch) { return ch - '0'; });
        Grid<bool> visited{heights.dims, false};
        visited[{1, 0}] = true;
        heights[{0, 0}] += 10;
        return heights[{0, 0}] == 11 && heights[{1, 1}] == 4 && visited[{1, 0}]
               && not visited[{0, 1}];
    }());
}  // namespace aoc2026::grid

// unordered_set<Position>, unordered_map<Position, T>, same for Offset
template <>
struct std::hash<aoc2026::grid::Position>
{
    std::size_t operator()(const aoc2026::grid::Position& position) const noexcept
    {
        return aoc2026::hashing::hash(position.row, position.col);
    }
};

template <>
struct std::hash<aoc2026::grid::Offset>
{
    std::size_t operator()(const aoc2026::grid::Offset& offset) const noexcept
    {
        return aoc2026::hashing::hash(offset.row, offset.col);
    }
};
