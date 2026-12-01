#!/usr/bin/env bash
# Usage: new-day.sh <day>   e.g. new-day.sh 3  ->  day03/
set -euo pipefail

root="$(cd "$(dirname "$0")/.." && pwd)"
if [[ $# -ne 1 || ! $1 =~ ^[0-9]+$ ]]; then
    echo "usage: $0 <day>" >&2
    exit 1
fi

day=$(printf 'day%02d' "$((10#$1))")
dir="$root/$day"
if [[ -e $dir ]]; then
    echo "$day already exists" >&2
    exit 1
fi

mkdir -p "$dir/src"
sed "s/dayNN/$day/g" "$root/template/CMakeLists.txt.in" > "$dir/CMakeLists.txt"
sed "s/dayNN/$day/g" "$root/template/main.cpp.in" > "$dir/src/main.cpp"
touch "$dir/src/input.txt"  # paste the puzzle input here (gitignored)
echo "add_subdirectory($day)" >> "$root/CMakeLists.txt"

echo "created $day: paste the input into $day/src/input.txt"
