# Activates the pixi environment when sourced, for tools that take an
# "environment file" (CLion toolchains):  . scripts/pixi-env.sh
# GUI apps on macOS may start without Homebrew on PATH, so look there too.
command -v pixi > /dev/null || PATH="/opt/homebrew/bin:$HOME/.pixi/bin:$PATH"
_aoc_root="$(cd "$(dirname "${BASH_SOURCE[0]:-$0}")/.." && pwd)"
eval "$(pixi shell-hook --manifest-path "$_aoc_root/pixi.toml" --shell bash)"
PATH="$_aoc_root/scripts/clion:$PATH"  # cmake wrapper, see scripts/clion/cmake
unset _aoc_root
