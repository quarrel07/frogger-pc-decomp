#!/bin/zsh
# Usage: tools/linknative.sh <LINK.EXE|LIB.EXE|CVTRES.EXE> [args...]   (or --where: print the folder of the
# native programs that it uses)
# Visual C++ 4.2's linker (4.20.6164), CVTRES and CVPACK translated to native arm64 code. Built locally,
# never committed: they are Microsoft's programs. LIB.EXE only starts LINK.EXE /LIB, so this does too.
# LINKNATIVE_TIME: the time stamp to write (seconds, decimal or 0x hex); without it, the clock.
# LINKNATIVE_RESTIME: the stamp CVTRES writes in the resources (default: LINKNATIVE_TIME).
# LINKNATIVE_LIB: the LIB path to search (default: VC 4.2's LIB folder).
# LINKNATIVE_TMP: the temporary folder (Windows path) for this link alone; temporary names then
# come out as Microsoft's runtime gives them, without the process id.
# LINKNATIVE_DRIVE_C: a folder that stands for drive C: (for paths the debug information records).
# LINK /DEBUG starts the native CVPACK too, when setup.py has made it.
# It uses NATIVE_DIR if it's set, or else build/native (tools/native/setup.py makes it).
root=${0:A:h:h}
bin=${${NATIVE_DIR:-$root/build/native}:a}/bin
[[ -x $bin/link ]] || { echo "linknative.sh: there is no native linker in $bin. Run: python3 tools/native/setup.py" >&2; exit 2 }
[[ $1 == --where ]] && { echo $bin; exit }
tool=${(L)1}
shift
vc="Z:${${root:A}//\//\\}\\reference\\msvc42\\MSDEV"
tmp=$root/out/linktmp
mkdir -p $tmp || exit 2
export NATIVECC_BIN=$bin TMP="Z:${tmp//\//\\}" LIB=${LINKNATIVE_LIB:-"$vc\\LIB"}
[[ -n $LINKNATIVE_TMP ]] && export TMP=$LINKNATIVE_TMP NATIVECC_TEMPNAM_PLAIN=1
export TEMP=$TMP
[[ -n $LINKNATIVE_TIME ]] && export NATIVECC_TIME=$LINKNATIVE_TIME
[[ -n $LINKNATIVE_RESTIME ]] && export NATIVECC_RESTIME=$LINKNATIVE_RESTIME
[[ -n $LINKNATIVE_DRIVE_C ]] && export NATIVECC_DRIVE_C=${LINKNATIVE_DRIVE_C:a}
case $tool in
  link.exe) NATIVECC_EXE="$vc\\BIN\\LINK.EXE" exec $NATIVECC_BIN/link "$@" ;;
  lib.exe) NATIVECC_EXE="$vc\\BIN\\LINK.EXE" exec $NATIVECC_BIN/link /LIB "$@" ;;
  cvtres.exe) NATIVECC_EXE="$vc\\BIN\\CVTRES.EXE" exec $NATIVECC_BIN/cvtres "$@" ;;
  *) echo "linknative.sh: only LINK.EXE, LIB.EXE and CVTRES.EXE are available" >&2; exit 2 ;;
esac
