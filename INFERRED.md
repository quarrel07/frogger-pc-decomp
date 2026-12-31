# What is inferred, not proven

A build with the original's bytes doesn't prove everything. This list names the stand-ins: code that isn't the original's and is there only because the files come out right with it. When new evidence settles one, the source and this list change together.

Most of them stand for functions that nothing called. The original linker threw those away, but they left marks: the order of the imports, the order of the library code, and which copy it kept of functions with the same bytes.

| Where | Stand-ins |
|---|---|
| FROGGER.EXE | 8 rows in `config/linker_standins.tsv` |
| SCEEUNIN.EXE | 2 in the source |
| VIDSETUP.EXE | 15 in the source |
| FROGNUKE.EXE, the three DLLs | none |

## FROGGER.EXE

Each row's evidence and what speaks against it are in the table; `config/README.md` explains it.

- **Four registry names** (`RegSetValueExA`, `RegCreateKeyExA`, `RegCloseKey`, and one more ADVAPI32 import whose name isn't known). Dropped code used them in the order set, create, close. The installer has another order. Microsoft's DirectPlay sample "Duel" sets before it creates, but it also queries in between and never closes, so it doesn't settle this.
- **`__chkstk`**: a dropped function with more than 4 KB of local variables. Its code isn't known.
- **One more KERNEL32 import** at the end of `u447e90.c`. A removed import leaves its place but not its name.
- **The empty text** behind " (Host)". A dropped function used it.
- **529 address fields.** Only their total is known, from the size of `.reloc`.
- **Six functions that LINK drops** are in the source with real evidence, but they aren't recovered from this exe: five are rebuilt from the press build (`config/dropped.tsv`), and `WideToAnsi` (`FROGGER/u41b020.c`) is in the game's installer.
- **Unused names.** 1,879 names in `FROGGER` (`pad_...`) are declared and never used. The compiler's choices depend on how many names it has seen. How many the original had in each file isn't known, or what they were.

## The setup programs

`SETUP.EXE`, the game's installer, isn't decompiled here, but it was built on the same day (January 5, 1998), shares the class `CSetupApp`, and was compiled without optimization. 18 functions of our `SetupApp.cpp`, compiled that way, are in it byte for byte. It still has functions that these two programs dropped, so it shows what stood behind several marks.

### SCEEUNIN.EXE

- **14 dropped functions are the installer's code.** Most of the former stand-ins stood for them. Ours, compiled like the installer, are the same there: byte for byte, or apart from where local variables stand on the stack, which follows their names (ours are made up). That can also change a function's size a little.
  - **Shown by this exe** (imports or library order): `MakePath`, `SetRegString`, `LoadDriverIcon`, `Trace`.
  - **Not shown, but part of the same shared class:** `IsInstalled`, `SetAutoRun`, `CancelRename`, `WriteLine`, `ReadLine`.
  - **Likely:** `AnsiToWide` and `WideToAnsi`. The imports show both uses, but in the other order than in the installer. `GuidFromString`, `ReadHex` and `HexDigit` are there only because they stand next to those two in the installer. The class and the place of these five are chosen.
- **2 fold order stand-ins** (`UninstallDlg.cpp`). Each has only the size and the place of an unknown dropped function. We found 1,069 other pairs of small functions that should do as well.
- **The fit is no proof.** With these functions in place, 2 stand-ins are enough where 9 were needed. But in a test, 11 of 34 sets of five made-up functions fit just as well as the five text functions.

### VIDSETUP.EXE

- **10 dropped functions are the installer's code**, the same way as in SCEEUNIN: `MakePath`, `SetRegString`, `LoadDriverIcon` and `Trace` are shown by this exe, the other six (here `MakeKey` too) come from the shared class. Three stand-ins stood for the first three.
- **8 fold order stand-ins**, as above: five in `VidWnd.cpp`, one each in `BaseDlg.cpp`, `PageDlg.cpp` and `MainDlg.cpp`. They are no more proof than SCEEUNIN's: 15 of the sets we built give the same exe.
- **6 more:** an unused dialog class of which only the empty message map is left (`PageA.cpp`), a function that uses a GDI class (`VidWnd.cpp`), 0x400 bytes that nothing uses (`VidWnd.cpp`), three unused local variables that count as one (`MainDlg.cpp`), and two places where only `x ? x : 0` gives the exe's registers (`VidWnd.cpp`). We found nothing that shows what the original had there.
- **1 more, a count of names.** `VIDSETUP/MainDlg.cpp` has two made-up declarations that nothing uses, because the compiler's choices there depend on how many names it has seen. What the original had there isn't known.
