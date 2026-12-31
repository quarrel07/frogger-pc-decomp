# What is inferred, not proven

A build with the original's bytes doesn't prove everything. This list names the stand-ins: code that isn't the original's and is there only because the files come out right with it. When new evidence settles one, the source and this list change together.

Most of them stand for functions that nothing called. The original linker threw those away, but they left marks: the order of the imports, the order of the library code, and which copy it kept of functions with the same bytes.

| Where | Stand-ins |
|---|---|
| FROGGER.EXE | 8 rows in `config/linker_standins.tsv` |
| SCEEUNIN.EXE | 12 in the source |
| VIDSETUP.EXE | 17 in the source |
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

`SETUP.EXE`, the game's installer, isn't decompiled here, but it was built on the same day (January 5, 1998), shares the class `CSetupApp`, and was compiled without optimization. 16 functions of our `SetupApp.cpp`, compiled that way, are in it byte for byte. It still has functions that these two programs dropped, so it shows what stood behind several marks.

- **Replaced:** `CSetupApp::Trace` (0x4078d0) in both programs, and `CSetupApp::LoadDriverIcon` (0x4076e2) in SCEEUNIN. Their names are ours.
- **5 stand-ins whose real function is very likely known** (2 in SCEEUNIN, 3 in VIDSETUP): `MakePath` (0x404f4d) and `SetRegString` (0x40529d) in both, and `LoadDriverIcon` in VIDSETUP. With each of them the import table is still exactly the exe's. They can't replace the stand-ins yet: with them LINK keeps other copies of some functions with the same bytes, and the fold order stand-ins below were fitted around the old ones.
- **1 for the two text conversions** in SCEEUNIN (`MessageDlg.cpp`). The installer has such a pair (0x40d625, 0x40d65b), but it gives the two imports in the wrong order.
- **17 fold order stand-ins** (9 in SCEEUNIN, 8 in VIDSETUP). Each has only the size and the place of an unknown dropped function. Other sets may do as well.
- **6 more in VIDSETUP:** an unused dialog class of which only the empty message map is left (`PageA.cpp`), a function that uses a GDI class (`VidWnd.cpp`), 0x400 bytes that nothing uses (`VidWnd.cpp`), three unused local variables that count as one (`MainDlg.cpp`), and two places where only `x ? x : 0` gives the exe's registers (`VidWnd.cpp`). We found nothing that shows what the original had there.
- **A count of names.** `VIDSETUP/MainDlg.cpp` had three made-up declarations, because the compiler's choices there depend on how many names it has seen. With `Trace` in the class they aren't needed. That is a fit, not proof: the original's class had more functions than ours, and with those declared the count is off again.
