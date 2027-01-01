# Frogger (1997) PC decompilation

A matching decompilation of the Windows version of Frogger (Hasbro Interactive and SCE Cambridge, 1997). It rebuilds the game, its three renderer DLLs and its three setup programs byte for byte from source.

| File | What it is | Size | SHA-1 |
|---|---|---|---|
| FROGGER.EXE | the game (v3.0e, built March 10, 1998) | 748,544 bytes | `dc117edddb5a161e5704173ddec1777f5a672f17` |
| MRGLD16R.DLL | the 3dfx Glide renderer | 70,144 bytes | `987ad92bcd358a9008e11983b348fb58baf5d283` |
| MRD3D16R.DLL | the Direct3D renderer for 16-bit color | 68,608 bytes | `9482a4824d28b31e2b5e6d84c31c14b14cdc350c` |
| MRD3D08R.DLL | the Direct3D renderer for 8-bit color | 121,340 bytes | `c252e0684cfa41d319133797b0fe59e06c29cf51` |
| FROGNUKE.EXE | the tool that clears high scores, level progress and keyboard settings | 154,624 bytes | `ce0fce81ac8d4787762ec5e38e5ee7590939b2fb` |
| SCEEUNIN.EXE | the uninstaller | 225,792 bytes | `c05abbc25b3487a3a7d6ca1cef0368c8c596525b` |
| VIDSETUP.EXE | the graphics settings program | 278,016 bytes | `f9883553059b2468c396220ee978da2c9154cfba` |

These are the files on the 1998 US rerelease disc, and the same files are in the official v3.0 patch. Versions 1.0 and 3.0u aren't supported.

The game and the DLLs are written in C and built with Visual C++ 4.2. The setup programs are written in C++ with MFC and built with Visual C++ 5.0.

## About the decompilation

- **No game files.** The repository holds only source code, with no game files and no Microsoft files. The parts of the original files that aren't code, such as built-in data, dialog boxes and icons, are copied from your disc when you build.
- **A few small pieces aren't original code.** The original linker threw away some unused code, and that left marks in the files that ordinary code can't reproduce. In a few other spots, only an unusual way of writing the code gives exactly the same result. These pieces are called stand-ins. Each one is labeled in the source, except the game's linker leftovers, which are listed in `config/linker_standins.tsv`. [INFERRED.md](INFERRED.md) lists them all, with what is known about each.
- **Names from the PlayStation version.** Most of the game's function names, and some of its variable names, come from the PlayStation version's source code, preserved by Highway Frogs in [frogger-psx](https://github.com/HighwayFrogs/frogger-psx). The PC game was ported from that code, and each PC function was matched to its PlayStation counterpart by comparing their code.
- **Earlier versions helped.** The DLLs' names come from debug versions of the same DLLs in a November 1997 release. Five functions the linker threw away from the game were rebuilt from a July 1997 prototype that still had them.

## AI disclosure

AI was heavily used in this project for the code, tools and documentation, with human guidance throughout. The build checks that the code matches the original programs.

## Installation

You need your own copies of:

- the Frogger PC game disc (v3.0e)
- the Visual C++ 4.2 disc (compiler 10.20.6166, linker 4.20.6164)
- the Visual C++ 5.0 disc (Visual Studio 97) and its Service Pack 1 or 2 (compiler 11.00.7022, linker 5.02.7132), for the setup programs only

The path to the repository can't contain spaces.

### Windows

#### Step 1: Install dependencies

Install [Python](https://www.python.org/) 3.9 or later and [Git](https://git-scm.com/), then clone the repository.

#### Step 2: Copy the game and Visual C++

| Copy | To |
|---|---|
| the whole game disc | `game\disc\` |
| `BIN`, `INCLUDE` and `LIB` from Visual C++ 4.2's `MSDEV` folder | `reference\msvc42\MSDEV\` |
| `MSDEV\REDIST\ANSI\MSVCRT40.DLL` from the Visual C++ 4.2 disc | `reference\msvc42_redist\` |
| Visual C++ 5.0's `DEVSTUDIO` folder | `reference\msvc50\DEVSTUDIO\` |
| Visual C++ 5.0's `DEVSTUDIO` folder again, then the service pack's `ALL\VC` and `ENU\VC` folders over its `VC` folder, and its `ALL\SHARED\BIN` folder over its `SharedIDE\BIN` folder | `reference\msvc50sp1\DEVSTUDIO\` |

#### Step 3: Build

```
py -3 tools\check_all.py
```

### macOS

#### Step 1: Install dependencies

Install Python 3.9 or later, Git, and [Wine](https://www.winehq.org/) or CrossOver, then clone the repository. With CrossOver, set `CX_BOTTLE` to the name of a bottle.

#### Step 2: Copy the game and Visual C++

| Copy | To |
|---|---|
| the whole game disc | `game/disc/` |
| `BIN`, `INCLUDE` and `LIB` from Visual C++ 4.2's `MSDEV` folder | `reference/msvc42/MSDEV/` |
| `MSDEV/REDIST/ANSI/MSVCRT40.DLL` from the Visual C++ 4.2 disc | `reference/msvc42_redist/` |
| Visual C++ 5.0's `DEVSTUDIO` folder | `reference/msvc50/DEVSTUDIO/` |
| Visual C++ 5.0's `DEVSTUDIO` folder again, then the service pack's `ALL/VC` and `ENU/VC` folders over its `VC` folder, and its `ALL/SHARED/BIN` folder over its `SharedIDE/BIN` folder | `reference/msvc50sp1/DEVSTUDIO/` |

Files copied from a disc are read-only, so run `chmod -R u+w reference` before copying the service pack over them.

#### Step 3: Build

```
python3 tools/check_all.py
```

#### Optional: native tools on Apple Silicon

On an Apple Silicon Mac, the game and the DLLs can be built with native copies of Visual C++ 4.2's compiler and linker instead of Wine. Setting them up takes about 8 minutes, once, and needs Xcode's command line tools, CMake, Ninja, Java (JDK 21 or later) and [Ghidra](https://ghidra-sre.org/) 12.1.4:

```
export GHIDRA_INSTALL_DIR=/path/to/ghidra
python3 tools/native/setup.py
```

### The result

`tools/check_all.py` builds all seven files and checks each one against your disc. It prints one line per file, and a successful build ends with:

```
7 of 7 files match byte for byte
```

To build a single file, use `tools/build.py` for the game, `tools/build.py --dll MRD3D08R` for a DLL, or `tools/setup_build.py VIDSETUP` for a setup program.

### Building a changed game

The normal build reports an error when the result isn't the original, and names the functions that differ. After changing the source, build with `--changed` instead. On Windows:

```
py -3 tools\build.py --changed
```

On macOS:

```
python3 tools/build.py --changed
```

A file that doesn't compile, or a failed link, still stops the build. Otherwise it ends with the number of functions that differ from the original, their names, and the path of the new exe, `build/exe/link/frogger.exe`. A change to one function can also change the compiled code of others in the same file. The build never runs the exe. To play it, put it in a copy of the installed game's folder.

A changed game is linked without the linker stand-ins. They aren't code of the game, and they only serve to make the unchanged source give the original's exact bytes.

The other programs have the same option:

| Program | Command | Result |
|---|---|---|
| a renderer DLL | `tools/build.py --dll MRD3D08R --changed` | `build/dlls/MRD3D08R.DLL` |
| a setup program | `tools/setup_build.py VIDSETUP --changed` | `build/setup/VIDSETUP/VIDSETUP.EXE` |

MRD3D08R.DLL and MRD3D16R.DLL share the source in `MRD3D/`, so a change there needs both built. New functions and variables go into the existing source files: the build refuses a file in `FROGGER/` without a function of the original.

## Project structure

```
FROGGER/   FROGGER.EXE
MRGLD16R/  MRGLD16R.DLL
MRD3D/     MRD3D08R.DLL and MRD3D16R.DLL (they share most of their source)
FROGNUKE/  FROGNUKE.EXE
SCEEUNIN/  SCEEUNIN.EXE
VIDSETUP/  VIDSETUP.EXE
config/    function lists, file layout, symbols, linker stand-ins
tools/     the build and the checks
```

## Tools used

Ghidra, decomp-permuter, and Wine (run through CrossOver on macOS).

## Credits

- [Kneesnap](https://github.com/Kneesnap), for [FrogLord](https://github.com/Kneesnap/FrogLord). The project's early tools for exploring the game's files were based on its code.
- The [Highway Frogs](https://github.com/HighwayFrogs) community, for preserving Frogger's prototypes and the PlayStation source code.
- The [LEGO Island decompilation](https://github.com/isledecomp/isle) team, for their notes on Visual C++ 4.2.

## Legal

This is a preservation and research project. It is not affiliated with or endorsed by any owner of Frogger.

- The code was rebuilt from the game's own files. Most function names, and some variable names, come from the PlayStation version's source code; no code was copied from it.
- The project claims no rights over the game or its code.
