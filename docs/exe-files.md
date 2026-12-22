# Source files in the US exe

Status: **measured** and **inferred** as each row says. 2026-12-18,
matching round 1, `bounds` unit. All addresses are on the US disc
(`SLUS_007.34`). `config/slus_007.34.yaml` names each file by the address
of its first function.

## How an edge is found

- Two functions that share one string literal are in one file. GCC 2.8.1
  shares a literal only in one file.
- In one file, the rodata order can be different from the text order (the
  `-O3` order, [`toolchain.md`](toolchain.md)). Across files, the two orders
  are the same.
- At `-O3`, a file puts its large functions first and its small functions
  last. So a small function directly before a large one marks a file edge.
  This rule is reliable only for small functions of about 35 instructions or
  fewer. Larger functions are inlined, or not, depending on the exact source.
- The strings of a file-scope table (`char *t[] = {...}`) come after the
  table, in reverse order. They show which file holds the table.

The test files that measured the `-O3` order were made with the pinned
`cc1`. They are not in the repo. The method is: compile a file of large and
small functions at `-O2` and at `-O3`, and compare the order of the text and
the rodata.

## Text edges

| Start | End | Evidence | Status |
|---|---|---|---|
| `0x80012F08` | `0x80014E6C` | First game text. Rodata order and text order differ for `0x80014BAC` and `0x80013B54`, so they are in one file. Small `0x80014E48` comes before large `0x80014E6C` | start measured, end inferred |
| `0x80014E6C` | `0x80015388` | Rodata order and text order differ for `0x80014E6C` and `0x80014FE8`. The `JOB\*.X` loader strings follow the order of the small functions. Small `0x80015314` comes before large `0x80015388` | inferred |
| `0x80015388` | `0x800158AC` | No rodata. Both edges come from the small-before-large rule | inferred |
| `0x800158AC` | `0x80016AE0` | CD code. One copy of the strings at `0x80010124`-`0x80010138` serves `0x80015BD8`, `0x80015DB8`, `0x800160B8`, `0x80016234` and `0x800165FC` | contents measured, start inferred |
| `0x80016AE0` | `0x80017104` | LZSS decompressor. Its functions reach globals through `lui $at`, and no other game code does. A private BSS block `0x8008AA80`-`0x8008BAAE` is used only by these functions | measured |
| `0x80017104` | `0x80018218` | Small `0x80018170` comes before large `0x80018218`. A possible inner edge is at `0x80017F34` | inferred |
| `0x80018218` | `0x8001BF7C` | **Not resolved: 75 functions.** Candidate edges: `0x800187F4`, `0x80019130`, `0x80019890`, `0x8001B06C` | open |
| `0x8001BF7C` | `0x8001E2E0` | Small `0x8001BF58` comes before large `0x8001BF7C`. Six large page functions are in the table at `0x80052388` (measured 2026-12-21: the two words after them are not code addresses), and the small helper `0x8001E1E8` that they all call comes last | inferred |
| `0x8001E2E0` | `0x80051090` | PsyQ 4.3 library ([`toolchain.md`](toolchain.md)). The object signatures cover all of it (2026-12-22): 416 objects, with one text subsegment for each in `config/slus_007.34.yaml` ([`sdk.md`](sdk.md)) | measured |
| `0x80051090` | `0x8005186C` | Game code, from the matched C (2026-12-21): seven `Shot_` functions that move and draw the flying object of the special training. Only `SpecialTraining_Run` (SM `0x800DB6F4`) calls `Shot_Start` (`0x800514A4`) and `Shot_Update` (`0x80051548`) | contents read |

## Rodata and data edges

| Address | Section | Evidence | Status |
|---|---|---|---|
| `0x800100C0` | .rodata | The last string of `0x80014D7C` ends here, and the first loader string starts here | measured, if the `0x80014E6C` text edge is correct |
| `0x80010124` | .rodata | The loader strings end, and the CD strings start | measured |
| `0x80010154` | .rodata | The CD block ends after the reversed strings of the `.data` table at `0x80051948` | measured |
| `0x800116D0` | .rodata | The table of `0x8001BF7C` and its jump table `0x800117A8` start here | measured |
| `0x80011C58` | .rodata | The first rodata that only the library uses | measured |
| `0x8005186C` | .data | The text ends here. `0x8005186C`-`0x800518C0` is a table of game function pointers | measured |

## Open

- The edges in `0x80018218`-`0x8001BF7C`.
- The rodata, the data and the BSS of the library are not split by object. The
  text is, on both discs ([`sdk.md`](sdk.md)).
