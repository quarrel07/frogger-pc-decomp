# Frogger (1997) PC decompilation

A matching decompilation of the Windows version of Frogger (Hasbro Interactive and SCE Cambridge, 1997): the game and its three renderer DLLs, written in C and built with Microsoft Visual C++ 4.2.

This repository contains no game files and no Microsoft files.

It builds these files:

| File | What it is | Size | SHA-1 |
|---|---|---|---|
| FROGGER.EXE | the game, v3.0e, built March 10, 1998 | 748,544 bytes | `dc117edddb5a161e5704173ddec1777f5a672f17` |
| MRGLD16R.DLL | the 3dfx Glide renderer | 70,144 bytes | `987ad92bcd358a9008e11983b348fb58baf5d283` |
| MRD3D16R.DLL | the Direct3D renderer, 16-bit color | 68,608 bytes | `9482a4824d28b31e2b5e6d84c31c14b14cdc350c` |
| MRD3D08R.DLL | the Direct3D renderer, 8-bit color | 121,340 bytes | `c252e0684cfa41d319133797b0fe59e06c29cf51` |

FROGGER.EXE is the program on the 1998 US rerelease disc, and the same file as `Frog_e.exe` in the official v3.0 patch. The DLLs are the ones in the disc's `DLLS` folder, and the same files are in the official v3.0 patch. Versions 1.0 and 3.0u aren't supported.

## Status

- All 1,198 game functions match the original byte for byte.
- The whole FROGGER.EXE rebuilds byte for byte, with 10 clearly marked linker stand-ins. The original linker removed functions that nothing called. Their code isn't in the executable, but they left traces: the order of some imports, two strings, and empty space in the relocation table. The stand-ins reproduce those traces. They aren't recovered code, and they're listed in `config/linker_standins.tsv`.
- Five of the removed functions were rebuilt from a July 1997 prototype that kept them (`config/dropped.tsv`).
- The starting values of the game's variables, its resources and a few tables aren't in the source. The build takes them from the game's own FROGGER.EXE.
- All three renderer DLLs rebuild byte for byte, and all 201 of their functions match.
- Two of those functions, MRD3DDrawGT3 and MRD3DDrawGT4, match only with one extra statement each: `switch (0) { }`. It produces no code, but it changes which register the compiler picks. It isn't original code, and it's marked in the source.
- The names, parameters and types in the DLLs come from debug builds of the same DLLs in an earlier release of the game (November 1997).
- As with FROGGER.EXE, the starting values of the DLLs' variables, their resources and the DirectX identifiers aren't in the source. The build takes them from the DLLs on your disc.

## Installation

The game and Visual C++ 4.2 aren't included. You need your own copies of:

- the Frogger PC game disc (the v3.0e version above)
- the Visual C++ 4.2 disc (compiler version 10.20.6166, linker version 4.20.6164)

The path to the repository can't contain spaces.

### Windows

#### Step 1: Install dependencies

Install [Python](https://www.python.org/) 3.9 or later and [Git](https://git-scm.com/), then clone the repository.

#### Step 2: Copy the game and Visual C++ 4.2

- Copy the whole game disc to `game\disc\`, so that `game\disc\FROGGER\FROGGER.EXE` exists.
- Copy the `BIN`, `INCLUDE` and `LIB` folders from Visual C++ 4.2's `MSDEV` folder to `reference\msvc42\MSDEV\`.
- Copy `MSVCRT40.DLL` from `MSDEV\REDIST\ANSI` on the Visual C++ 4.2 disc to `reference\msvc42_redist\`.

#### Step 3: Build

```
py -3 tools\build.py
```

### macOS

#### Step 1: Install dependencies

Install Python 3.9 or later, Git, and [Wine](https://www.winehq.org/) or CrossOver, then clone the repository. With CrossOver, set `CX_BOTTLE` to the name of a bottle.

#### Step 2: Copy the game and Visual C++ 4.2

- Copy the whole game disc to `game/disc/`, so that `game/disc/FROGGER/FROGGER.EXE` exists.
- Copy the `BIN`, `INCLUDE` and `LIB` folders from Visual C++ 4.2's `MSDEV` folder to `reference/msvc42/MSDEV/`.
- Copy `MSVCRT40.DLL` from `MSDEV/REDIST/ANSI` on the Visual C++ 4.2 disc to `reference/msvc42_redist/`.

#### Step 3: Build

```
python3 tools/build.py
```

#### Optional: native tools on Apple Silicon

On an Apple Silicon Mac, the build can use native copies of Visual C++ 4.2's compiler and linker instead of Wine. Setting them up takes about 8 minutes, once, and needs Xcode's command line tools, CMake, Ninja, Java (JDK 21 or later) and [Ghidra](https://ghidra-sre.org/) 12.1.4:

```
export GHIDRA_INSTALL_DIR=/path/to/ghidra
python3 tools/native/setup.py
```

After that, `python3 tools/build.py` uses them.

### The result

A successful build ends with:

```
FROGGER.EXE matches v3.0e (SHA-1 dc117edddb5a161e5704173ddec1777f5a672f17), built with 10 linker stand-ins
```

Before it starts, the build checks that FROGGER.EXE and Visual C++ 4.2's compiler and linker are the right versions. `--no-standins` builds without the stand-ins, which doesn't match the original. `tools/check.py` checks each function on its own.

### The DLLs

To build one DLL:

```
python3 tools/build.py --dll MRD3D08R
```

To build all four files and check each one against your disc:

```
python3 tools/check_all.py
```

It prints one line per file and how many match byte for byte. The DLL builds have been tested on macOS, with the native tools and with CrossOver, but not yet on Windows.

## Project structure

```
FROGGER/   FROGGER.EXE: the C source, one file per original source file, and its declarations
MRGLD16R/  MRGLD16R.DLL, the 3dfx Glide renderer
MRD3D/     MRD3D08R.DLL and MRD3D16R.DLL, the Direct3D renderers (they share most of their source)
config/    function lists, file layout, symbols, variable owners, linker stand-ins
tools/     the build and the checks
```

## Tools used

Ghidra, decomp-permuter, and Wine (run through CrossOver on macOS).

## Credits

- [Kneesnap](https://github.com/Kneesnap), for [FrogLord](https://github.com/Kneesnap/FrogLord). We based our early tools for exploring the game's files on its code.
- The [Highway Frogs](https://github.com/HighwayFrogs) community, for preserving Frogger's prototypes.
- The [LEGO Island decompilation](https://github.com/isledecomp/isle) team, for their notes on Visual C++ 4.2.

## Legal

This is a preservation and research project. It is not affiliated with or endorsed by any owner of Frogger.

- The code was rebuilt from the Windows version's own FROGGER.EXE and DLLs. No original source code was used.
- The project claims no rights over the game or its code.
