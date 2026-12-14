# CLAUDE.md

Advent of Code 2026 in C++26. The owner writes solutions by hand in CLion.
Don't write or change solutions unless asked.

## Toolchain

Tools come from pixi (`pixi.toml`): clang 23, libc++ 23, cmake >= 4.5, ninja,
conan. Libraries (fmt, ctre, unordered_dense, svector) come from Conan (`conanfile.txt`, profile
`conan/pixi`). `pixi run conan-install` writes
`build/conan/<preset>/conan_toolchain.cmake`, which the presets use as their
toolchain file. CONAN_HOME is the project-local
`.conan2/`; never touch `~/.conan2`.
Don't use Homebrew or system compilers. Build through pixi or with the
presets, which point at `.pixi/envs/default/bin`:

```bash
pixi run build              # conan install + configure + build (debug)
pixi run day 3              # build + run day03 (debug); --release for release
pixi run new-day 4          # scaffold day04 from template/
```

## Layout

- `dayNN/src/main.cpp`, created from `template/main.cpp.in`. Namespace
  `aoc2026::dayNN`. Input is `dayNN/src/input.txt` (gitignored, never commit
  inputs). Its absolute path is compiled in as `AOC_INPUT`.
- `util/src/*.cppm`: module `aoc`, one partition per file, namespaces
  `aoc2026::<area>`. Include tests as `static_assert`s next to the code.
  Text grids use `grid::` (`Position{row, col}`, offsets, `Direction`,
  `Dimensions`, `CharGrid` view, owning `Grid<T>`); `geometry2d::Point{x, y}`
  is for planar coordinates.
- Each day's CMakeLists.txt is just `aoc_day(<target> <sources>)`, defined in
  the top-level CMakeLists.txt.

## Conventions

- `import std;`, `import fmt;` and `import aoc;`. Only headers that provide
  macros (`<cassert>`) or have no module (`<ctre.hpp>`) are `#include`d, and
  they go before the imports. Never `#include <fmt/...>`.
- Solutions are constexpr and checked against the example with `static_assert`.
- Print with `fmt::println` (fmt 12); custom types get `format_as`. No
  `FMT_COMPILE` through the module: use the `_cf` literal from
  `fmt::literals`. `third_party/fmt/fmt.cppm` is fmt's `src/fmt.cc` and must
  match the fmt version in `conanfile.txt`.
- Hash containers: `import ankerl.unordered_dense;` (`ankerl::unordered_dense::map`
  / `set`, faster than `std::unordered_*`, not constexpr). Never include its
  header. `third_party/unordered_dense/unordered_dense.cppm` must match the
  version in `conanfile.txt`. Keys use `std::hash`; util types have one.
  For vectors, pairs, tuples and nested ranges pass `hashing::Hash` (boost::hash
  style; `hashing::hash(x)`, `hash(a, b, ...)`, `combine(seed, x)`). Never specialize
  `std::hash` for std types.
- Small vectors: `import ankerl.svector;` (`ankerl::svector<T, N>`), a wrapper
  module in `third_party/svector/`. libc++ has no `std::inplace_vector`.
- libc++ 23 lacks `views::cartesian_product` (use `views::product`/`grid`),
  `views::slide`, `views::chunk` (use `aoc2026::views::chunk`),
  `std::generator` and `std::inplace_vector`. Floating-point `<cmath>` is
  not constexpr: use `numerics::sqrt` / `numerics::isqrt`. See README for
  replacements.
- Flags the std module must share (hardening, sanitizers) go through
  `add_compile_options`, never `add_compile_definitions`.
- Format with the repo `.clang-format` (`pixi run format`).
