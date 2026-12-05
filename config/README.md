# config

The tables that the build and the checks read. Notes on the ones whose rows need explaining:

## linker_standins.tsv

**These rows are not recovered code**, and they are no evidence of what the original code was. Some functions of the original were dropped by LINK (/OPT:REF), but they left traces in the exe: the order of some library code and imports, which copy of two texts was kept, and empty space in .reloc. A few of these functions are rebuilt from another build and are in src/game (config/dropped.tsv). The code of the others isn't known: each row stands for a trace that is left without them. The rows were chosen so that the exe fits. Other rows give exactly the same bytes (tools/linker_standins_test.py shows two other sets). build.py links twice: without these rows (the recovered source, which isn't the original) and with them. What they do to the exe:

- 3 bytes of its texts come from the two text rows: "-" (2d 00 at 0x474de4) and "" (00 at 0x474de8). They are copies of texts that our own objects have too. LINK keeps one copy of each, and with the rows it is the row's. No other text, data, code, import or address field does.
- The name rows change only the order of library code, its data and imports, and the alignment and header fields that follow from it.
- The fields row makes .reloc bigger: 1,024 more zero bytes at the end of the file, and 4 bytes in the headers.

The evidence is only about a row's place. ARBITRARY: chosen only to fit. The columns are explained in tools/linker_standins.py. The numbers of places that fit were measured before the functions of config/dropped.tsv were in src/game, with 13 rows.

## dropped.tsv

Functions that no used code calls in the press build of July 21, 1997, rebuilt from ITS machine code. LINK drops them from our exe. They are NOT recovered from v3.0e: no v3.0e exe has their code, so its own copies may have been different, or not there. tools/dropped_check.py explains the columns and compares the functions with your own copy of the press exe.

## vars_evidence.tsv

Owners of variables from another compiled build, only where v3.0e's exe shows no user, no pointer and no certain place. tools/own_vars.py reads this, and explains when it refuses a row. Every owner here is "likely" at most.

## index_bases.tsv

Addresses that code uses only as the base of an index, in front of the table itself (table[i - 64]), and inside another variable. The code alone can't say which variable is meant, so each row is outside evidence, "likely" at most. tools/own_vars.py checks what the exe can show.
