# Source files in the US exe

Status: **measured** and **inferred** as each row says. 2026-12-18,
matching round 1, `bounds` unit. The files of `0x80017F34`-`0x8001BF7C` were
measured 2026-12-25 on both discs. All addresses are on the US disc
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
| `0x80012F08` | `0x80014E6C` | First game text. Rodata order and text order differ for `0x80014BAC` and `0x80013B54`, so they are in one file. Small `0x80014E48` comes before large `0x80014E6C` | start measured, end inferred |
| `0x80014E6C` | `0x80015388` | Rodata order and text order differ for `0x80014E6C` and `0x80014FE8`. The `JOB\*.X` loader strings follow the order of the small functions. Small `0x80015314` comes before large `0x80015388` | inferred |
| `0x80015388` | `0x800158AC` | No rodata. Both edges come from the small-before-large rule | inferred |
| `0x800158AC` | `0x80016AE0` | CD code. One copy of the strings at `0x80010124`-`0x80010138` serves `0x80015BD8`, `0x80015DB8`, `0x800160B8`, `0x80016234` and `0x800165FC` | contents measured, start inferred |
| `0x80016AE0` | `0x80017104` | LZSS decompressor. Its functions reach globals through `lui $at`, and no other game code does. A private BSS block `0x8008AA80`-`0x8008BAAE` is used only by these functions | measured |
| `0x80017104` | `0x80017F34` | Two functions. `Model_SetObjPos` (`0x80017E1C`) is before `Model_PoseAndDraw` (`0x80017104`) on JP, and its body is inlined there. The repo still has two C files | measured (scratch build) |
| `0x80017F34` | `0x8001B3FC` | `src/main/80017F34.c`, 51 functions: memory card, sound, pictures, models. See "The three files" | measured |
| `0x8001B3FC` | `0x8001B878` | `src/main/8001B3FC.c`, 7 functions: text | measured, but the place of `0x8001B834` is inferred |
| `0x8001B878` | `0x8001BF7C` | `src/main/8001B878.c`, 20 functions: the modes | measured, but the place of `0x8001BF58` is inferred |
| `0x8001BF7C` | `0x8001E2E0` | The start is measured: small `0x8001BF58` comes before large `0x8001BF7C`. Six large page functions are in the table at `0x80052388` (measured 2026-12-21: the two words after them are not code addresses), and the small helper `0x8001E1E8` that they all call comes last | inferred |
| `0x8001E2E0` | `0x80051090` | PsyQ 4.3 library ([`toolchain.md`](toolchain.md)). The object signatures cover all of it (2026-12-22): 416 objects, with one text subsegment for each in `config/slus_007.34.yaml` ([`sdk.md`](sdk.md)) | measured |
| `0x80051090` | `0x8005186C` | Game code, from the matched C (2026-12-21): seven `Shot_` functions that move and draw the flying object of the special training. Only `SpecialTraining_Run` (SM `0x800DB6F4`) calls `Shot_Start` (`0x800514A4`) and `Shot_Update` (`0x80051548`) | contents read |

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

- `80017104.c` and `80017E1C.c` are one file. The join matches on both discs in a
  scratch build, with the source order `0x80017E1C`, `0x80017104`. It is not done in the repo.
- The files before `0x80017104`, the file of `0x8001BF7C` and the file of
  `0x80051090` can get the same test. The JP order in
  `config/slps_015.14.yaml` agrees with the edges in the table (read, not
  compiled as joined files). It mixes the seven `Shot_` functions too.
- The rodata, the data and the BSS of the library are not split by object. The
  text is, on both discs ([`sdk.md`](sdk.md)).
