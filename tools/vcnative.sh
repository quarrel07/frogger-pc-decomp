#!/bin/zsh
# Usage: tools/vcnative.sh CL.EXE [args...]   (or --where: print the folder of the native programs that it uses)
# Visual C++ 4.2's CL, C1 and C2 translated to native arm64 code (never committed: they are
# Microsoft's compiler). Same arguments and output as tools/vc42.sh, without Wine. Only CL.EXE is available.
# It uses NATIVE_DIR if it's set, or else build/native (tools/native/setup.py makes it).
# Measured 2026-11-22: about 0.05 s per compile of a src/game file (vc42.sh: about 0.6 s);
# objects byte-identical to vc42.sh's for every src/game file that there was then.
root=${0:A:h:h}
[[ $1 == --where || $1 == CL.EXE || $1 == cl.exe ]] || { echo "vcnative.sh: only CL.EXE is available" >&2; exit 2; }
dir=${NATIVE_DIR:-$root/build/native}
dir=${dir:a}
if [[ -x $dir/bin/cl ]]; then
  bin=$dir/bin
else
  echo "vcnative.sh: there is no native compiler in $dir. Run: python3 tools/native/setup.py" >&2
  exit 2
fi
[[ $1 == --where ]] && { echo $bin; exit }
shift
vc="Z:${${root:A}//\//\\}\\reference\\msvc42\\MSDEV"
mkdir -p $dir/tmp || exit 2
tmp="Z:${dir//\//\\}\\tmp"
NATIVECC_BIN=$bin NATIVECC_EXE="$vc\\BIN\\CL.EXE" INCLUDE="$vc\\INCLUDE" LIB="$vc\\LIB" TMP=$tmp TEMP=$tmp exec $bin/cl "$@"
