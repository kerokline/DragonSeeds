# Source files in the US exe

Status: **measured** and **inferred** as each row says. 2026-12-18,
matching round 1, `bounds` unit. The files of `0x80017F34`-`0x8001BF7C` were
measured 2026-12-25 on both discs, and the files before them and after the
library on 2026-12-26. All addresses are on the US disc
(`SLUS_007.34`) if a line does not name JP. `config/slus_007.34.yaml` names each file by the address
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
- **The JP order shows the source order.** The JP compiler (Cygnus GCC
  `cygnus-2.7.2-970404`) writes the functions in the order of the source file,
  also at `-O3`. GCC 2.8.0 at `-O3` first writes the functions that are too
  large to inline, in source order. Then it writes the others, in the order of
  their first declaration. So one source file gives the two orders.
- A file is one block of text on each disc. If a function is between two
  functions of one file on one disc, it is in that file too.
- The strings of a file-scope table (`char *t[] = {...}`) come after the
  table, in reverse order. They show which file holds the table.

The test files that measured the `-O3` order were made with the pinned
`cc1`. They are not in the repo. The method is: compile a file of large and
small functions at `-O2` and at `-O3`, and compare the order of the text and
the rodata.

## Text edges

| Start | End | Evidence | Status |
|---|---|---|---|
| `0x80012F08` | `0x80014E6C` | `src/main/80012F08.c`, 14 functions (10 on JP): the main loop, the display, the fade, the random numbers, the pad pause. See "The six files" | measured, but the place of the first four functions and of `0x80014E48` is inferred |
| `0x80014E6C` | `0x80015388` | `src/main/80014E6C.c`, 8 functions: the overlay loaders | measured, but the place of the last five functions is inferred |
| `0x80015388` | `0x800158AC` | `src/main/80015388.c`, 4 functions: the pads and the screen mode | measured, but the place of `0x80015388` is inferred |
| `0x800158AC` | `0x80016AE0` | `src/main/800158AC.c`, 15 functions: the file reads | measured |
| `0x80016AE0` | `0x80017104` | LZSS decompressor, 10 functions. Its functions reach globals through `lui $at`, and no other game code does. A private BSS block `0x8008AA80`-`0x8008BAAE` is used only by these functions. Another compiler built it | the two edges are measured. That it is one file is inferred, and it is not joined |
| `0x80017104` | `0x80017F34` | `src/main/80017104.c`, 2 functions. `Model_SetObjPos` (`0x80017E1C`) is before `Model_PoseAndDraw` (`0x80017104`) in the source, and `-O3` puts its body there | measured |
| `0x80017F34` | `0x8001B3FC` | `src/main/80017F34.c`, 51 functions: memory card, sound, pictures, models. See "The three files" | measured |
| `0x8001B3FC` | `0x8001B878` | `src/main/8001B3FC.c`, 7 functions: text | measured, but the place of `0x8001B834` is inferred |
| `0x8001B878` | `0x8001BF7C` | `src/main/8001B878.c`, 20 functions: the modes | measured, but the place of `0x8001BF58` is inferred |
| `0x8001BF7C` | `0x8001E2E0` | The start is measured: small `0x8001BF58` comes before large `0x8001BF7C`. Six large page functions are in the table at `0x80052388` (measured 2026-12-21: the two words after them are not code addresses), and the small helper `0x8001E1E8` that they all call comes last | the start is measured. That it is one file is inferred, and it is not joined |
| `0x8001E2E0` | `0x80051090` | PsyQ 4.3 library ([`toolchain.md`](toolchain.md)). The object signatures cover all of it (2026-12-22): 416 objects, with one text subsegment for each in `config/slus_007.34.yaml` ([`sdk.md`](sdk.md)) | measured |
| `0x80051090` | `0x8005186C` | `src/main/80051090.c`, 7 functions, after the library: the `Shot_` functions that move and draw the flying object of the special training. Only `SpecialTraining_Run` (SM `0x800DB6F4`) calls `Shot_Start` (`0x800514A4`) and `Shot_Update` (`0x80051548`) | measured, but the place of `0x80051714` and `0x800517A0` is inferred |

## The six files of 2026-12-26

Measured 2026-12-26 on both discs. Each C file has its functions in the JP
order. With GCC 2.8.0 at `-O3` it gives the US order, and with the JP compiler
it gives the JP order. All 50 functions match on US, and all 46 twins match on JP.
Do not sort the functions or the prototypes.

| C file | Too large to inline | Can be inlined | JP start |
|---|---|---|---|
| `80012F08.c` | `0x80012F08`-`0x80014790`, 6 functions | `0x800149F4`-`0x80014E48`, 8 functions | `0x80012CCC` |
| `80014E6C.c` | `0x80014E6C` | `0x80014FE8`-`0x80015314`, 7 functions | `0x80013C48` |
| `80015388.c` | `0x80015388`, `0x80015520` | `0x80015758`, `0x80015810` | `0x80014140` |
| `800158AC.c` | `0x800158AC`-`0x80016234`, 6 functions | `0x800165A0`-`0x80016A98`, 9 functions | `0x80014670` |
| `80017104.c` | `0x80017104` | `0x80017E1C` | `0x80015EE8` |
| `80051090.c` | `0x80051090`, `0x800512F0` | `0x800514A4`-`0x800517A0`, 5 functions | `0x8004F598` |

**Joins that the US order refutes.** Each pair of neighbors was compiled as one
file at `-O3`. The JP order stays correct in each one, so JP alone cannot show
these edges.

| Join | Result on US |
|---|---|
| `80012F08.c` and `80014E6C.c` | `0x80014E6C` moves before `0x800149F4` |
| `80014E6C.c` and `80015388.c` | `0x80015388` and `0x80015520` move before `0x80014FE8` |
| `80015388.c` and `800158AC.c` | The six large functions of `800158AC.c` move before `0x80015758` |
| `80017104.c` and `80017F34.c` | `0x80017E1C` moves after the large functions of `80017F34.c` |

**Functions with no proof from the order.** An edge inside a file is excluded only
if it divides the two orders into different groups. Some functions are at the
same end of the file on both discs. The order test passes for them, but it cannot
fail. They are in the file for another reason, so their places are **inferred**:

- `0x80012F08`, `0x8001365C`, `0x80013844` and `0x800139F8` are first on both discs. On
  US, the BSS variables that only one of them uses are mixed with those that only
  `0x80013B54`, `0x80014790` or `0x80014BAC` uses (`0x80084338`-`0x8008A978`). The
  files from `0x80017F34` on have their variables in separate blocks.
- `0x800150E8`-`0x80015314` are last on both discs. They have the form of
  `Load_Dm` (`0x80014FE8`), which is not last.
- `0x80015388` is first on both discs. It reads the pads, as its neighbors do.
- `0x80051714` and `0x800517A0` are last on both discs. Only this file calls them.
- `0x80014C84`, `0x80014D7C` and `0x80014E48` are not on JP. The first one is after
  `0x80013B54` in the source, because `-O3` does not put its body there. The edge at
  `0x80014E6C` keeps the three out of the next file. For `0x80014E48` there is no
  other proof.

**What the joins show about the source.**

- `0x80013B54` is not on JP. It is before `Fade_Update` (`0x80014790`) in the source:
  with the other order, the US order is wrong. It is after `Cd_Init`
  (`0x80014BAC`), because the strings of `Cd_Init` are before its jump table.
- `Str_Find`, `File_ReadSync`, `Host_ReadFile` and `Host_ReadSectors` are plain
  functions, and `-O3` puts their bodies into the callers after them. The C had
  copies written by hand. One body of `Host_ReadSectors` now gives the function
  and its inlined copy, and it needs no `REFACTOR(layout)` block.
- `Cd_FindTocEntry` (`0x800158AC`) matched with a shorter copy loop, but then GCC
  could inline it: its place was wrong, and `Cd_FindFile` held its body. The C has two
  more steps in the loop now. The source form is not known.

**Two groups that are not joined.** In a scratch build, one C file for each group
gives the correct order on both discs. But the order test cannot fail for them, so it does
not support a join:

- The LZSS file (`0x80016AE0`-`0x80017104`). GCC 2.7.2 built it on both discs. That
  compiler keeps the source order, so the order is the same with one file or ten.
- The option menu (`0x8001BF7C`-`0x8001E2E0`). The order is the same on the two
  discs: the large pages first, and the small `0x8001E1E8` last. Each division
  into files gives the same order.

## The three files of `0x80017F34`-`0x8001BF7C`

Measured 2026-12-25 on both discs. The JP range is `0x80016D2C`-`0x8001ACAC`.
The C files have the functions in the source order. Do not sort them by address.

| C file | Too large to inline | Can be inlined | JP start |
|---|---|---|---|
| `80017F34.c` | `0x80017F34`-`0x8001A1E4`, 21 functions | `0x8001A624`-`0x8001B324`, 30 functions | `0x80016D2C` |
| `8001B3FC.c` | `0x8001B3FC`, `0x8001B490` | `0x8001B5A4`-`0x8001B834`, 5 functions | `0x8001A134` |
| `8001B878.c` | `0x8001B878` | `0x8001B948`-`0x8001BF58`, 19 functions | `0x8001A57C` |

**What proves the edges at `0x8001B3FC`, `0x8001B878` and `0x8001BF7C`.** At each
one, a function that GCC can inline comes before one that it cannot. In one
file, GCC 2.8.0 writes them the other way around. The test compiled the matched
C with a marker function after it, and looked at the order.

**What refutes a join.** These joins were compiled with GCC 2.8.0 at `-O3`:

| Join | Result on US |
|---|---|
| `80017F34.c` and `8001B3FC.c` | Each function matches, but `0x8001B3FC` and `0x8001B490` move before `0x8001A624` |
| `8001B3FC.c` and `8001B878.c` | Each function matches, but `0x8001B878` moves before `0x8001B5A4` |
| `8001B878.c` and `8001BF7C.c` | Each function matches, but `0x8001BF7C` moves before `0x8001B948` |

So a join in which each function matches is not a proof. The JP order is the
same with these joins and without them, because the JP compiler does not move
functions. JP alone cannot show these edges.

**What proves that no edge is inside a file.**

- On US, all 21 large functions of `80017F34.c` come before its 30 small ones.
  On JP, small and large functions are mixed. JP starts with the small
  `0x8001A6A8` and ends with the large `0x8001A1E4`. No edge can divide the two
  orders into the same groups. This refutes the old candidates `0x800187F4`,
  `0x80019130`, `0x80019890` and `0x8001B06C`.
- The same rule joins the functions of the other two files. It does not hold
  `0x8001B834` and `0x8001BF58`: each one is the last of its file on both
  discs. `0x8001B834` writes `gTextSprite`, as its neighbors do. `0x8001BF58`
  has the form of the other `Run` functions of the modes. Their places are
  **inferred**.
- One C file gives the US order with GCC 2.8.0, and the JP order with the JP
  compiler. All 78 functions match on both discs.
- Three functions hold the body of a smaller function that is before them in
  the source: `Menu_MoveListCursor` holds `Snd_PlaySe`, `Menu_DrawChoiceBox`
  holds `Sprite_Set` and `Box_Set`, and `Portrait_Load` holds `Tim_LoadAt`. The C
  has plain calls now, and `-O3` makes the retail code. With `-O2`, these three
  functions do not match and the US order is wrong. A copy written by hand could
  give the same code, so the inlining alone is not a proof. The two orders are.
- On US, the work variables of the files are in blocks, in the order of the files:

  | C file | Variables that no other exe C file uses |
  |---|---|
  | `80017F34.c` | `0x8008D770`-`0x800937C4` |
  | `8001B3FC.c` | `0x800937C8`, `0x800937F8` |
  | `8001B878.c` | `0x80093840`-`0x80093858` |
  | the file of `0x8001BF7C` | `0x80093870`-`0x800938B4` |

  Some variables with one user are not in these blocks: `D_8005AC40`, `0x80084340`,
  `0x8008A998`, `0x80088690`, and two variables of LIBGS (`0x80097260`,
  `0x80097264`). In the first block, some variables have other users too. So
  this agrees with the edges, but it is not a proof.

**Not proven.** The order of the prototypes in `80017F34.c` and `8001B878.c` is
made from the US text order. The definition order alone does not give it: at
least eight functions of `80017F34.c` are at other places. A header of the game with that
order is the likely source, and `0x8001B2E8` and `0x8001B324` were probably not
in it (**inferred**, they come last).

**`Snd_ApplyBgmVolume` (`0x8001A9A0`)** had a `u8` local. It matched, but GCC could
not inline it, so its place in the file was wrong. With an `s32` local, the code is the
same and the place is correct. So the place of a function is also a test
of its C.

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

- The LZSS file and the option menu are probably one source file each. The function
  order cannot prove it ("Two groups that are not joined"). Look for other evidence.
- The rodata, the data and the BSS of the library are not split by object. The
  text is, on both discs ([`sdk.md`](sdk.md)).
