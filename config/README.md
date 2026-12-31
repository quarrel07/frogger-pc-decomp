# config

The tables that the build and the checks read. Notes on the ones whose rows need explaining:

## linker_standins.tsv

**These rows are not recovered code**, and they are no evidence of what the original code was. Some functions of the original were dropped by LINK (/OPT:REF), but they left traces in the exe: the order of some library code and imports, which copy of a text was kept, and empty space in .reloc. A few of these functions are rebuilt from another build and are in FROGGER (config/dropped.tsv). The code of the others isn't known: each row stands for a trace that is left without them. The rows were chosen so that the exe fits. Other rows give exactly the same bytes (tools/linker_standins_test.py shows two other sets). build.py links twice: without these rows (the recovered source, which isn't the original) and with them. What they do to the exe:

- 1 byte of its texts comes from the text row: "" (00 at 0x474de8). It is a copy of a text that our own objects have too. LINK keeps one copy, and with the row it is the row's. No other text, data, code, import or address field does.
- The name rows change only the order of library code, its data and imports, and the alignment and header fields that follow from it.
- The fields row makes .reloc bigger: 1,024 more zero bytes at the end of the file, and 4 bytes in the headers.

The evidence is only about a row's place. ARBITRARY: chosen only to fit. The columns are explained in tools/linker_standins.py. The numbers of places that fit were measured before the functions of config/dropped.tsv were in FROGGER, with 13 rows.

Two rows went when their function was found: `WideToAnsi` in FROGGER/u41b020.c stands for the early use of WideCharToMultiByte and for the text "-" in front of " (Host)". The DirectPlay samples of Microsoft's DirectX SDK have a small function that passes this text to this import. That one function explains two traces that had nothing to do with each other before is the evidence; its place in the file, its name and its exact wording aren't known. It isn't in config/dropped.tsv, because no build that we have contains it.

## dropped.tsv

Functions that no used code calls in the press build of July 21, 1997, rebuilt from ITS machine code. LINK drops them from our exe. They are NOT recovered from v3.0e: no v3.0e exe has their code, so its own copies may have been different, or not there. tools/dropped_check.py explains the columns and compares the functions with your own copy of the press exe.

## vars_evidence.tsv

Owners of variables from another compiled build, only where v3.0e's exe shows no user, no pointer and no certain place. tools/own_vars.py reads this, and explains when it refuses a row. Every owner here is "likely" at most.

## index_bases.tsv

Addresses that code uses only as the base of an index, in front of the table itself (table[i - 64]), and inside another variable. The code alone can't say which variable is meant, so each row is outside evidence, "likely" at most. tools/own_vars.py checks what the exe can show.

## dlls/*_vars.tsv

The variables of each DLL that have starting values, and the ones that no source file defines yet (build.py --dll NAME). The kinds:

- c: the C defines it under #ifdef GAME_DATA, and its values are an include file (<address>.h) written at build time from your own DLL: each 4-byte field as a number, or, where the DLL's .reloc lists it, as the name or the text it points to.
- copied: a variable with starting values, copied from your own DLL at build time (address in the disc DLL), put in front of the owner object. Pointers that the DLL's .reloc lists become relocations to the name at their target. The name - is a variable of the owner that the debug build names nowhere: its bytes, without a name.
- common: a COMMON (uninitialized) variable of this size. The rows are in the order of their addresses in the disc DLL (the addresses that its code uses for them). LINK 4.20 places COMMON variables in the reverse order of the symbols that define them, so the build writes them last row first. Names and sizes are from the debug builds' types. In MRGLD16R, the two arrays declared without a length have 15 elements (the space before the next variable in both builds).
- rdata (Direct3D): read-only constants of the DirectX SDK's dxguid.lib (the GUIDs), copied from your own DLL at build time as one block placed after the objects.
- alias (Direct3D): a second name the C uses for the variable that starts at that address.
- static (Direct3D): a copied variable that only its owner's C uses (static in that file): its name stays inside the owner's object.

## setup/*.tsv

The setup programs' functions. <PROGRAM>_functions.tsv lists every function of the exe with its address and size; <PROGRAM>_names.tsv gives, for each one that the source defines, its symbol in the objects (tools/setupmatch.py). A span in the names file means that the functions table splits that function into several rows, and the whole span is compared.
