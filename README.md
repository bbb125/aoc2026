# Advent of Code 2026

C++26 solutions. Like 2025, solutions are written as constexpr functions and
checked against the puzzle example with `static_assert`. New this year:
`import std;`, a clang 23 + libc++ toolchain from pixi, and the util library
as a C++ module (`import aoc;`).

## Setup

```bash
pixi install                    # clang 23, libc++, cmake 4.5, ninja, conan into .pixi/
pixi run conan-install          # fmt, ctre, unordered_dense, svector for the debug preset
pixi run conan-install-release  # ... and for release
pixi run build                  # conan-install + configure + build (debug)
```

pixi provides the toolchain, Conan provides the libraries (`conanfile.txt`:
fmt, ctre, unordered_dense, svector). `conan install` uses the profile `conan/pixi` (pixi's clang 23,
libc++, cppstd 26) and writes `conan_toolchain.cmake` and the package configs
to `build/conan/<preset>/`. The CMake presets load that file as their
toolchain. It lives outside the preset build dirs, so CLion's "Reset Cache"
doesn't delete it. Rerun the conan-install tasks after changing
`conanfile.txt`.

Conan uses a project-local home, `.conan2/`, set in the pixi env, so
`~/.conan2` and the Homebrew conan are left alone. The only tracked file in it
is `settings_user.yml`, which adds clang 23 because conan 2.32 doesn't list it
yet. Remove that file once conan catches up.

### CLion (one time)

CLion's bundled CMake (4.3) is too old for `import std`. Point CLion at the
pixi tools:

1. Run `pixi install`, `pixi run conan-install` and
   `pixi run conan-install-release` first. The presets need the pixi tools and
   the conan toolchain files.
2. Settings → Build, Execution, Deployment → Toolchains → `+` → System.
   Name it **`pixi`** (the presets refer to it by that name) and set:
   - Add environment → From file: `<project>/scripts/pixi-env.sh`. CLion
     sources it (it runs `pixi shell-hook`) before CMake, builds and run
     configurations, so they all see the activated env (`PATH`, `CONAN_HOME`).
   - CMake: `cmake`. Through the environment file this resolves to
     `scripts/clion/cmake`, which runs pixi's cmake and then repairs the File
     API reply. CMake 4.5.1 writes the `import std` target with a dangling
     source-group index, and CLion 2026.2 then fails with
     "CMake File API: Index: 0" and loads no targets. Don't point this field at
     `.pixi/envs/default/bin/cmake` directly.
   - Build Tool: `<project>/.pixi/envs/default/bin/ninja`
   - C Compiler: `<project>/.pixi/envs/default/bin/clang`
   - C++ Compiler: `<project>/.pixi/envs/default/bin/clang++`
   - Debugger: Bundled LLDB
3. Settings → Build, Execution, Deployment → CMake: enable the `debug` and
   `release` presets and disable the default `Debug` profile.
4. CLion's built-in terminal isn't covered by the toolchain; run `pixi shell`
   there.

Run configurations need no working directory: each binary has the absolute
path to its `src/input.txt` compiled in (`AOC_INPUT`). Pass a path as the first
argument to run on another file.

## Daily workflow

```bash
pixi run new-day 2         # creates day02/ from template/, adds it to CMakeLists.txt
# paste the input into day02/src/input.txt (gitignored)
pixi run day 2             # build + run debug
pixi run day 2 --release   # build + run release
pixi run day 2 other.txt   # run on a different input
pixi run format            # clang-format everything
```

`template/main.cpp.in` reads the input into `lines` and passes it to
`solve1` / `solve2`. Paste the example into `example` and fix the expected
values in the `static_assert`s.

## Build flags

- Debug: ASan + UBSan, libc++ hardening in debug mode, pattern-initialized
  locals. Set `-DAOC_SANITIZERS=` to turn the sanitizers off.
- Release: `-O3 -mcpu=native`.
- `-fconstexpr-steps=1000000000` so whole solutions can run at compile time.
- `#embed` is allowed (`-Wno-c23-extensions`).

Flags that the std module must share with the code importing it go through
`add_compile_options()`. CMake does not apply `add_compile_definitions()` to
the std module.

## libc++ 23 gaps

These are missing from libc++ 23 (found while porting 2025 and probing):

| Missing                          | Use instead                                    |
|----------------------------------|------------------------------------------------|
| `std::views::cartesian_product`  | `aoc2026::views::product(a, b)`, `views::grid(rows, cols)` |
| `std::views::slide(n)`           | `std::views::adjacent<N>` (N known at compile time) |
| `std::views::chunk(n)`           | `aoc2026::views::chunk(n)` (sized random-access ranges) |
| `std::generator`                 | none                                           |
| `std::inplace_vector`            | `ankerl::svector<T, N>` (`import ankerl.svector;`), or `std::array` + size |
| constexpr `std::sqrt`, `std::abs(double)` | `aoc2026::numerics::sqrt` (switches to `std::sqrt` once `__cpp_lib_constexpr_cmath >= 202306L`), `numerics::isqrt` for integers |

## fmt

Output goes through fmt 12 (header-only, from Conan), not `std::format`: it has
`format_as`, compile-time formatting and better range support. It's used as a
module, `import fmt;`. Conan's package has only the headers, so fmt's module
unit (`src/fmt.cc`) is vendored as `third_party/fmt/fmt.cppm` and built
against them with `FMT_IMPORT_STD`. When bumping fmt in `conanfile.txt`,
replace that file with `src/fmt.cc` of the new version and update
`AOC_FMT_MODULE_VERSION` in `CMakeLists.txt`. Configure fails if they differ.

Modules don't export macros, so `FMT_COMPILE` and `FMT_STRING` aren't
available. Use the `_cf` literal instead:

```cpp
using namespace fmt::literals;
fmt::format_to(out, "{}-{:x}"_cf, 42, 255);
```

Don't `#include <fmt/...>` anywhere: the module and the headers declare
different entities.

## unordered_dense

ankerl's `unordered_dense` (from Conan) is the fast hash map/set, used as a
module: `import ankerl.unordered_dense;`, then `ankerl::unordered_dense::map`
and `set`. Like fmt, Conan ships only the header, so its module unit
(`src/ankerl.unordered_dense.cpp`) is vendored as
`third_party/unordered_dense/unordered_dense.cppm` and built with
`ANKERL_UNORDERED_DENSE_STD_MODULE=1` (`import std` inside). Bump it the same
way as fmt: replace the file and update `AOC_UNORDERED_DENSE_MODULE_VERSION`.

The module is built without the SSE2/NEON group probe (upstream's choice:
the intrinsics don't cross the module boundary in clang). Keys need
`std::hash` or `ankerl::unordered_dense::hash`; the util types (`grid::Position`,
`geometry2d::Point`, ...) have `std::hash`. It is not constexpr, so use it in
code that only runs at run time.

Keys without `std::hash` (vectors, pairs, tuples, nested ranges) take
`aoc2026::hashing::Hash`, which works like `boost::hash`. `std::hash` must not
be specialized for std types, so pass it as the hash type instead:

```cpp
ankerl::unordered_dense::map<std::vector<int>, int, hashing::Hash> seen;
```

`hashing::hash(x)` picks by concept (`std::hash`, then range, then
pair/tuple), `hashing::hash(a, b, ...)` combines several values (handy for
`std::hash` specializations of your own structs) and `hashing::combine(seed, x)`
is `boost::hash_combine`.

## svector

`ankerl::svector<T, N>` (from Conan) is a small vector that keeps up to N
elements inline, the stand-in for `std::inplace_vector`, which libc++ 23
lacks (svector also grows past N). It has no upstream module, so
`third_party/svector/svector.cppm` wraps the header: `import ankerl.svector;`.
