#!/bin/zsh
# Usage: tools/vc42.sh <CL.EXE|LINK.EXE|DUMPBIN.EXE|...> [args...]
# Runs a Visual C++ 4.2 tool (the compiler that this project uses) through
# CrossOver, in the current folder. The tools come from the Visual C++ 4.2 disc
# and live in reference/msvc42/MSDEV (not committed). CX_BOTTLE names the CrossOver bottle
# (default "Frogger VC42", which keeps them apart from other Windows programs; create it once with
#   cxbottle --bottle "Frogger VC42" --create --template win10_64)
# Measured 2026-11-21: about 0.6 s per compile when warm, about 0.15 s per compile
# with 10 running at once; about 2 s for the first call after Wine has gone idle.
# (wibo produced identical objects but took 1.2 s per compile and 0.74 s with 10 at once.)
# Visual C++ 4.2 breaks on paths with spaces: keep sources and outputs out of such paths.
set -e
root=${0:A:h:h}
cx=/Applications/CrossOver/CrossOver.app/Contents/SharedSupport/CrossOver/bin
vc="Z:${root//\//\\}\\reference\\msvc42\\MSDEV"
tool=$1; shift
WINEPREFIX="$HOME/Library/Application Support/CrossOver/Bottles/${CX_BOTTLE:-Frogger VC42}" WINEDEBUG=-all \
  WINEPATH="$vc\\BIN" INCLUDE="$vc\\INCLUDE" LIB="$vc\\LIB" exec "$cx/wineloader" "$vc\\BIN\\$tool" "$@"
