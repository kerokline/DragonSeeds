# The data map

Status: **measured** 2026-12-22 on both discs (US `SLUS_007.34`, JP
`SLPS_015.14`), at commit `727709d`, before any data moved to C. The numbers
are those of that commit. The data of all eight images is in C
now ([`native-data.md`](native-data.md)), and the tracked table has only the
objects that are still asm. A line that
says **inferred** follows from the numbers and is not a measurement.

The question: what is in the asm data, and how much work is the move from asm
to C (PLAN, phase 5)? This file describes the objects. It has no content of
the game.

## Result

- The two discs have almost the same work. US has 1,994 initialized game
  objects (529,948 bytes), and JP has 1,996 (454,728 bytes).
- **40% of the US bytes are zero**: 617 objects, 213,284 bytes. They need no
  disc. 206,916 of these bytes are in `JOB/VS.X`.
- **Only 99 US objects (7,340 bytes) hold addresses.** The other 1,895 objects
  are plain numbers or text. JP has 101 objects (7,268 bytes).
- splat found 770 of the 1,811 address words in the US game data. The JP twin
  confirms 1,041 more.
- 163 of the 1,936 US definitions need a decision by a person. 102 of them are
  in `JOB/SM.X`.
- The PsyQ library has 150,184 bytes of the data on US. They do not move to C.

## How to measure it again

```
make && make VERSION=jp
python3 tools/native/datamap.py
python3 tools/native/datamap.py --version us --list sm --to build/sm.tsv
python3 tools/native/datamap.py --check
```

The tool needs both builds, because it compares the two discs. It needs clang
for the types. Run it in WSL or Linux. On Windows it prints the tables with no
type, and it cannot write or check the tracked table. The numbers here are
from WSL (clang 21.1.8), and from a copy of the tree and of its build
(`--tree`).

An **object** is the space from one label to the next label or to the end of
the section. splat makes a label for each address that code or data uses, and
for each name in `config/`. A cell in a table is `objects / bytes`.

The byte totals agree with the splat configs and with
[`native-spike.md`](native-spike.md): 24,240 of `.rodata`, 615,540 of `.data`
and 273,128 of BSS on US. The object counts do not agree, and they must not.
The spike counts the 1,612 addresses that C names. This file counts all 2,422
labels.

## 1. Objects by section

| Image | US `.rodata` | US `.data` | US BSS | JP `.rodata` | JP `.data` | JP BSS |
|---|---|---|---|---|---|---|
| exe | 166 / 11,360 | 319 / 37,828 | 516 / 273,128 | 161 / 10,888 | 314 / 37,376 | 580 / 273,328 |
| CM | 5 / 40 | 41 / 27,204 | 0 | 5 / 48 | 40 / 21,436 | 0 |
| DM | 35 / 780 | 144 / 103,412 | 0 | 31 / 1,360 | 141 / 96,748 | 0 |
| O1 | 0 | 9 / 788 | 0 | 0 | 9 / 672 | 0 |
| SM | 70 / 7,772 | 976 / 198,280 | 0 | 72 / 10,284 | 987 / 138,812 | 0 |
| TM | 15 / 232 | 56 / 10,708 | 0 | 16 / 232 | 54 / 7,920 | 0 |
| VM | 15 / 232 | 72 / 11,296 | 0 | 16 / 232 | 70 / 8,468 | 0 |
| VS | 19 / 3,824 | 480 / 226,024 | 0 | 19 / 3,800 | 487 / 225,916 | 0 |
| **Total** | **325 / 24,240** | **2,097 / 615,540** | **516 / 273,128** | **320 / 26,844** | **2,102 / 537,348** | **580 / 273,328** |

C files already make 4,857 bytes of `.rodata` on US and 4,747 on JP: the jump
tables and some constants. They are not in the table.

## 2. Game data and library data

The tool reads each relocation of each linked object. Code in the library
range gives the owner "library", and all other code gives "game". An object
that only data points to has the owner of that data. An object with no
reference has the owner of its neighbors.

| | US | JP |
|---|---|---|
| Library, exe `.rodata` | 121 / 4,784 | 122 / 4,736 |
| Library, exe `.data` | 284 / 34,952 | 280 / 34,628 |
| Library, exe BSS | 279 / 40,352 | 284 / 40,464 |
| Library, `JOB/DM.X` (LIBPRESS) | 23 / 70,096 | 24 / 70,100 |
| **Game, `.rodata` and `.data`** | **1,994 / 529,948** | **1,996 / 454,728** |
| Game, BSS | 237 / 232,776 | 288 / 188,019 |
| Not known, BSS | 0 | 8 / 44,845 |

Code decides 2,444 US objects, data that points to them decides 433, and the
place decides 61 (3,735 bytes).

**The library ranges.** The initialized library data is one block on each
disc. No game object is in it.

| Section | US | JP |
|---|---|---|
| Exe `.rodata` | `0x80011C58`-`0x80012F08` | `0x80011A4C`-`0x80012CCC` |
| Exe `.data` | `0x800523A8`-`0x8005AC30` | `0x80050844`-`0x80058F88` |
| Exe BSS | `0x800938B8`-`0x8009D650`, and `0x8005AC30` (8 bytes) | Mixed with the game: 130 runs |

- Correction (2026-12-22, the exe data lane, **inferred** from the form of
  the bytes): the library `.data` starts 8 bytes earlier, at US `0x800523A0`
  and JP `0x8005083C`. These 8 bytes are a stamp of the library, and no C
  reads them. The `.data` of each exe has 12 blocks of this form.
- The start of the US `.rodata` block is the start of the segment
  `psyq/rodata` in the splat config. The two were found in different ways.
- The JP BSS has no library block. A JP object takes the owner of its US
  twin where it has no other evidence.
- `JOB/DM.X` has 15 words with a hardware register address, in 9 objects. All
  are in the LIBPRESS data. No game object has one, so the seam for these
  registers is in the platform layer.

**Library data that game code reads.** The tool finds the 8 symbols of
[`sdk.md`](sdk.md) and two more names:

- `D_8009728E` (US). Only `Gfx_InitDisplay` (`src/main/80012F08.c`) writes it. It is between
  library objects, `0x16` bytes after `GsDRAWENV`. **inferred**: it is a field
  of the library structure at `GsDRAWENV`.
- `gBootPicturesFile` (US). The library start code (LIBSN `SNMAIN`) uses the address
  as a number. The object is game data.

## 3. Address words

An address word is a word whose value is the address of code or data. It needs
a symbol in the C, so that a 64-bit host gets a real pointer.

| Image | US, no address | US, with addresses | US words | JP, no address | JP, with addresses | JP words |
|---|---|---|---|---|---|---|
| exe | 67 / 7,856 | 13 / 1,596 | 392 | 60 / 7,312 | 13 / 1,588 | 390 |
| CM | 45 / 27,228 | 1 / 16 | 4 | 44 / 21,468 | 1 / 16 | 4 |
| DM | 149 / 32,908 | 7 / 1,188 | 297 | 142 / 26,836 | 6 / 1,172 | 293 |
| O1 | 9 / 788 | 0 | 0 | 9 / 672 | 0 | 0 |
| SM | 979 / 202,768 | 67 / 3,284 | 806 | 989 / 145,856 | 70 / 3,240 | 806 |
| TM | 70 / 10,920 | 1 / 20 | 5 | 69 / 8,132 | 1 / 20 | 5 |
| VM | 86 / 11,508 | 1 / 20 | 5 | 85 / 8,680 | 1 / 20 | 5 |
| VS | 490 / 228,632 | 9 / 1,216 | 302 | 497 / 228,504 | 9 / 1,212 | 301 |
| **Total** | **1,895 / 522,608** | **99 / 7,340** | **1,811** | **1,895 / 447,460** | **101 / 7,268** | **1,804** |

This table has the game data without BSS.

**What they point to (US).** 146 point to a function of the same image, and
1,646 to data of the same image. 19 words of the exe point into the memory of
the overlays. No word of an overlay points into the exe, and none points to
BSS. JP gives 143, 1,642 and 19.

**How the plain numbers were tested.** splat writes some addresses as numbers.
The two discs put the same thing at different addresses. So the tool compares
each number in the RAM range with the same word of the JP twin.

| Result (US, game data) | Words | Where |
|---|---|---|
| It points to the twin object on the other disc | 563 | exe 339, VS 224 |
| Each disc points into its own image | 478 | DM 231, SM 247 |
| **A fixed address**, the same on both discs | 30 | exe 20, VS 10 |
| A number, not an address | 1 | SM |

- The 30 fixed addresses are in 11 objects. The game loads files at these
  addresses. They need the macro for PS1 addresses (PLAN, section 4), not a
  symbol.
- No word that splat wrote as an address has the same value on both discs.
- Of the 885 address words in the spike, 770 are in game data and 115 are in
  library data.

**Places with no label.** The address words of the US game data point to 653
places inside an object. They are in 8 objects, and most are lists of short
strings: `gSeBankFileNames` and `gMemClearDebugFormat` in the exe, `gNameChars` and
`gNameCharsBlank` in DM, and `gNameChars` and `gNameCharsBlank` in SM. Give each
string its own object, or write the address as the object and an offset.

**The type hides the address.** 20 of the 99 US objects have addresses, but
no declaration has a pointer (3,756 bytes). Most are `s32` arrays. On a 64-bit
host each one is a defect. The largest are `gNameCellChars` (DM, 270 words),
`gDragonFiles` (exe, 220 words) and `gBattleDragonFiles` (VS, 220 words).

## 4. Types in the C

The tool compares all declarations of an object. "Widest" is one declaration
that contains each field of the others at the same offset with the same type.

| Game objects without BSS | US | JP |
|---|---|---|
| One type | 1,343 / 385,308 | 1,327 / 340,912 |
| The widest type holds the others | 106 / 18,572 | 102 / 16,708 |
| Unclear | 72 / 21,040 | 71 / 17,112 |
| No C declaration | 473 / 105,028 | 496 / 79,996 |

| Game BSS | US | JP |
|---|---|---|
| One type | 147 / 192,479 | 190 / 153,802 |
| Widest | 15 / 4,688 | 19 / 6,328 |
| Unclear | 57 / 33,642 | 63 / 23,139 |
| No C declaration | 18 / 1,967 | 24 / 49,595, with the 8 "not known" |

- 629 US game objects are declared in two or more files, and 250 of them
  disagree (JP: 659 and 255). The spike has 695 and 269. It also counts the
  library data and the names that have no label of their own.
- Of the 473 US objects with no declaration, 431 are used only through a
  pointer in other data. 406 of these are in SM, and most are text lines. No
  code and no data refers to the other 42 (1,616 bytes).

## 5. The end of each object

| Game objects without BSS | US | JP |
|---|---|---|
| The declared size agrees with the space | 220 | 196 |
| An array with no bound, and the space holds whole elements | 1,142 | 1,135 |
| An array with no bound, and a part of an element stays | 14 | 15 |
| The declared size is smaller than the space | 118 | 123 |
| The declared size runs over the next label | 27 | 31 |
| No declaration | 473 | 496 |

- **159 US objects have an end that is not sure** (rows 3 to 5), and 169 on
  JP. Row 2 is weak evidence: only the next label gives the bound.
- 88 US game objects start inside another declared object. The C has names for
  places with no label in 81 more objects. In both cases the name must become
  a field. This count includes BSS.
- US code uses a constant address past the end of 46 objects (812 bytes). Such
  an object and the next one are possibly one object.

## 6. Kind

The tool finds the kind from the words, not from the C.

| Kind, US game data without BSS | Confidence | Objects / bytes |
|---|---|---|
| All bytes zero | high | 617 / 213,284 |
| Glyph text ([`text.md`](text.md)) | high | 692 / 212,348 |
| Glyph text with other codes | medium | 13 / 3,068 |
| ASCII text | high | 103 / 1,384 |
| ASCII text, more than one string | medium | 4 / 4,792 |
| Shift-JIS text | medium | 24 / 1,108 |
| Table of data pointers | high | 77 / 6,716 |
| Table of function pointers | high | 18 / 484 |
| Structure with addresses and numbers | high | 4 / 140 |
| Structures (the C says so) | medium | 109 / 45,160 |
| Numbers | medium | 272 / 38,940 |
| Numbers, no declaration | low | 18 / 2,352 |
| One value of 4 bytes or less | medium | 43 / 172 |

- The exe tables that point into overlay memory are in the row of data
  pointers. The C declares them as function pointers.
- The jump tables of C functions are in C already. All jump tables that are
  still asm are library data.
- The JP glyph codes have a wide range. So the tool uses the kind of the US
  twin for JP text. Without a twin the confidence is low.

## 7. US against JP

The tool looks for a twin of each game object, BSS included, in this order:

1. The same name. The JP region maps give a JP address to a US name.
2. The same place in a paired function of the same size (`config/pairs.txt`).
3. The same address word in two paired objects.
4. The same content, one time only on each disc.
5. The same labels, with the same sizes, between two pairs.

| Image | US objects | Twin, same size | Twin, other size | US with no twin | JP with no twin | Same content |
|---|---|---|---|---|---|---|
| exe | 317 | 181 | 96 | 40 | 92 | 52 |
| CM | 46 | 32 | 11 | 3 | 2 | 28 |
| DM | 156 | 90 | 48 | 18 | 10 | 86 |
| O1 | 9 | 7 | 1 | 1 | 1 | 7 |
| SM | 1,046 | 387 | 618 | 41 | 54 | 367 |
| TM | 71 | 36 | 33 | 2 | 1 | 33 |
| VM | 87 | 40 | 42 | 5 | 4 | 37 |
| VS | 499 | 446 | 41 | 12 | 19 | 440 |
| **Total** | **2,231** | **1,219** | **890** | **122** | **183** | **1,050** |

- 1,655 pairs come from the name, 1 from code, 422 from an address word, 4
  from the content and 27 from the order.
- "Same content" does not count address words, and it does not include BSS.
- "Other size" can be real, or one disc can have one more label. Most in SM
  are text lines (**inferred**).
- **Cross-check.** Paired library and game functions of the same size give
  5,812 pairs of data references. 5,806 agree with the twin table. The other 6
  are one symbol: `gActiveBuffer` (`0x800972FC`) (US), which LIBGS `GS_133` to `GS_135` read. On
  JP they read `0x8009AEEC`, and the region map gives JP `0x8009B958`. This is
  an open question, not examined.

## 8. BSS

BSS has no content, so it is not game data. A C definition with no value is
sufficient.

- Only the exe has BSS: 237 US game objects (232,776 bytes). The overlays keep
  their zero variables in `.data`.
- The US game BSS is in C since 2026-12-22 ([`native-data.md`](native-data.md),
  "The BSS of the exe"). The JP game BSS is in C too, with the library
  labels between the game objects. The tables of this file have the counts
  from before that change, when the tool read the labels of one asm file.
- `datamap.py` reads the BSS files since 2026-12-23. A symbol of a BSS file
  has no type in the ELF, so the tool takes each symbol in the space of
  that file as an object. `config/data-map.txt` has 547 BSS rows: 513 US
  objects (273,128 bytes) and 508 JP objects (273,328 bytes). The byte
  totals agree with the table from before the change.
- US has 211 game objects with a type and 21 filler objects. JP has 200 and
  22 (2026-12-23, after the work of the LZSS file became one struct). 203 game objects have a pair, 201 by name and 2 by order. 271 library
  objects have a pair.
- 13 US game objects and 2 JP game objects have no pair. No filler object
  has a pair. The JP filler objects have the owner `unclear`, because the
  JP rule for an object with no pair and no code is the place.
- One name of the JP region map has no row now: `D_8009728E` at JP
  `0x800931AE`. It is a place inside the library block `GsDRAWENV`, and
  `src/main/bss_jp.c` makes no label for it.
- The US exe file stores the zeros of BSS. The JP file stops at `0x80060800`.
  `tools/pad_exe.py` writes the zeros that each file has (comments in
  `config/slus_007.34.yaml` and `config/slps_015.14.yaml`).
- 63 US objects have an end that is not sure, and 57 have no clear type. So
  the BSS move is type work, not data work.
- The asm of the exe also has labels past the end of its BSS. They are in the
  memory of the overlays, and the tool leaves them out.

## 9. The work and a proposed order

Each definition is in one column. The table does not count objects that start
inside another object, and it does not count BSS.

| Image (US) | Definitions | All zero | Plain | Text, no declaration | Addresses | Type | End | Two or more |
|---|---|---|---|---|---|---|---|---|
| exe | 80 / 9,452 | 6 | 58 | 1 | 12 | 1 | 1 | 1 |
| CM | 45 / 27,232 | 14 | 28 | 0 | 1 | 2 | 0 | 0 |
| DM | 144 / 33,848 | 37 | 77 | 13 | 6 | 8 | 2 | 1 |
| O1 | 5 / 716 | 3 | 1 | 0 | 0 | 0 | 1 | 0 |
| SM | 1,020 / 205,580 | 161 | 356 | 401 | 65 | 21 | 14 | 2 |
| TM | 70 / 10,912 | 13 | 54 | 0 | 1 | 0 | 2 | 0 |
| VM | 84 / 11,444 | 14 | 68 | 0 | 1 | 0 | 1 | 0 |
| VS | 488 / 229,220 | 312 | 156 | 0 | 9 | 7 | 4 | 0 |
| **Total** | **1,936 / 528,404** | **560** | **798** | **415** | **95** | **39** | **25** | **4** |

JP has 1,935 definitions (449,392 bytes): 553, 792, 414, 96, 48, 27 and 5.

- **All zero, plain and text** are 1,773 of the 1,936 US definitions. A tool
  can write them from the description.
- **The last four columns** are the 163 definitions that a person must look
  at. JP has 176.

The order below is **inferred** from the table.

| Step | Images | US definitions | To look at | Why |
|---|---|---|---|---|
| 1 | O1 | 5 | 1 | The smallest image, with no address word. |
| 2 | TM, VM, CM | 199 | 8 | The cheapest full images. VM and TM have 2 and 3 to look at. One lane can do all three. |
| 3 | DM | 144 | 17 | One lane. Its library data (70,096 bytes) stays asm. |
| 3 | VS | 488 | 20 | One lane. 312 definitions are zero. 220 of its 302 address words are in one table. |
| 3 | SM | 1,020 | 102 | Two or three lanes, by address range. They share one config file, so one person merges. |
| 4 | exe | 80, and 237 in BSS | 15, and the BSS types | Last. All images use its names, so a type change touches the files of each lane. |

After step 2, five or six lanes can run at the same time: DM, VS, two or three
for SM, and the exe. The exe lane must own each declaration of an exe object.

**The hardest objects**, most first (US):

1. The exe BSS: 57 objects with no clear type, and 63 with an end that is not
   sure. `gSave` is here.
2. The four tables of SM with the weapon and reflector values, and
   `gRosterNames` (9,280 bytes). Their files declare different types.
3. The string lists that 653 places point into (section 3).
4. The five exe tables that point into the overlays: `gDmModeFuncs`,
   `gStoryModeFuncs`, `gVmModeFuncs`, `gCmModeFuncs` and `gTmModeFuncs`. The step number of
   a mode selects the entry. `gStoryModeFuncs` has functions of DM, O1 and SM. All
   overlays load at one address, so an address alone does not name a function.
5. The 4 definitions in the last column: `gOverlayBase` (`0x80010140`) (exe), `gBreedNameLists` and
   `D_80106590` (SM), and one in DM.

**A limit of the file order.** The game `.rodata` that is still asm is between
the `.rodata` of C files. It is 8 pieces in the exe, 17 in SM and 8 in DM on
US. Each piece must stay at its place, so it needs a C file of its own or a
place in the C file next to it.

## The tracked table

[`config/data-map.txt`](../config/data-map.txt) has one row for each object
that is still asm, library data included, and one row for each BSS object
that a C file defines. The columns are `image`, `section`,
`owner`, `us_addr`, `jp_addr`, `us_size`, `jp_size`, `us_refs`, `jp_refs`,
`state`, `type`, `inside`, `us_name` and `jp_name`.

- The two `refs` columns count the address words. `type` and `state` come from
  the declarations in `src/`.
- The table does not have the kind, the zero mark or the fixed addresses,
  because these columns come from the content. `--list` prints them, and
  `--to` writes only to `build/`.
- When the initialized data of an image moves to C, its rows go away. The
  BSS rows stay, because BSS has no content.
- When an image moves to C, run `--write`. Run `--write` after each move,
  and after a change of names or declarations.

## What the map does not measure

- **The true ends.** A label is the only bound of 1,142 US arrays.
- **The meaning of the 30 fixed addresses**, and which file is at each one.
- **Offsets that are not addresses.** A word that counts bytes from a base is
  a plain number here.
- **The owner of 8 JP BSS objects** (44,845 bytes). Answered by the JP BSS
  lane ([`native-data.md`](native-data.md), "The BSS of the exe"): seven are
  places inside game objects, and one is in the library range.
- **Element types of the text.** The kind says "glyph text", but 415 US text
  objects have no declaration.
