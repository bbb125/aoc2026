#!/usr/bin/env bash
# Usage: run-day.sh <day> [input-file] [--release]
#   builds and runs dayNN; pass a file to run on something other than src/input.txt
set -euo pipefail

root="$(cd "$(dirname "$0")/.." && pwd)"
preset=debug
args=()
for arg in "$@"; do
    case $arg in
        --release) preset=release ;;
        *) args+=("$arg") ;;
    esac
done
if [[ ${#args[@]} -lt 1 || ! ${args[0]} =~ ^[0-9]+$ ]]; then
    echo "usage: $0 <day> [input-file] [--release]" >&2
    exit 1
fi

day=$(printf 'day%02d' "$((10#${args[0]}))")
cd "$root"
if [[ ! -f build/$preset/build.ninja ]]; then
    if [[ $preset == release ]]; then pixi run configure-release; else pixi run configure; fi
fi
cmake --build --preset "$preset" --target "$day"
"build/$preset/$day/$day" "${args[@]:1}"
