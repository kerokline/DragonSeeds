# The native compile spike

Status: **measured** 2026-12-22 on both discs (US `SLUS_007.34`, JP
`SLPS_015.14`), at commit `07f39d345f0e`. A line that says **inferred**
follows from the numbers and is not a measurement.

The file and line references in this doc are for that commit. The shared
exe header (`include/exe.h`, 2026-12-22) moved lines in 400 C files and
removed some of the declarations that this doc names. Run the tool again
for the current tree.

The question: how far is the matching C from a 64-bit host program (PLAN,
phase 5)? The spike compiles each C file for x86-64 and counts what goes
wrong. It does not link, and no program runs.

## Result

- Each C file passes the syntax check of GCC 15.2 with no change: 543 of 543
  on US and 534 of 534 on JP. Clang 21.1 rejects one file.
- 13 files give no x86-64 object. Each one has MIPS inline assembly for the
  GTE. There is no other cause of an error.
- With the assembly taken out, each file gives an object on both discs, with
  both compilers. These objects cannot run.
- The large work is not in the syntax. It is the data that is still asm, the
  declarations that disagree, the library, and the PS1 addresses.

## How to measure it again

```
python3 tools/native/spike.py --version us --cc gcc
python3 tools/native/spike.py --version jp --cc clang
```

Run it in WSL or Linux. Each table below is output of this tool. The tool
reads the current tree, so a rename changes some counts. The numbers here are
from a copy of commit `07f39d345f0e` (`git archive`, then `--tree`). That tree
had no changes. The logs quote the source, so they stay in
`build/native-spike/`.

| Item | Value |
|---|---|
| GCC | `gcc (Ubuntu 15.2.0-16ubuntu1) 15.2.0` |
| Clang | `Ubuntu clang version 21.1.8 (6ubuntu1)` |
| Flags | `-std=gnu89 -ffreestanding -fno-builtin -Iinclude -DVERSION_US` (or `-DVERSION_JP`) |
| Warnings | `-Wall -Wextra` and the lists `WARN` and `WARN_CC` in the tool |
| Windows target | `clang --target=x86_64-pc-windows-msvc -fsyntax-only`. It needs no Windows SDK, because the C includes no system header. |

The tool does not define `PSX` or `_LANGUAGE_C`. No C file and no C header
tests them.

The shim is `tools/native/shim.h`, given with `-include`. It replaces
`include/include_asm.h` with nothing, and each macro of `include/gte.h` with
a call to a function that does not exist. "Asm out" goes one step more: the
tool compiles a copy of the C in which a call replaces each asm statement.
That removes 11 statements in 6 files of `src/job/vs/`: `8009FCE0.c`,
`800B278C.c`, `800B31A0.c`, `800B4364.c`, `800B7C54.c` and `800C276C.c`.

## 1. Files that compile

Each cell is: clean / warnings only / errors.

| Run | US, GCC | US, clang | JP, GCC | JP, clang |
|---|---|---|---|---|
| Syntax only, no shim | 489 / 54 / 0 | 409 / 133 / 1 | 469 / 65 / 0 | 393 / 140 / 1 |
| Syntax only, shim | 489 / 54 / 0 | 409 / 133 / 1 | 469 / 65 / 0 | 393 / 140 / 1 |
| Object at `-O2`, no shim | 415 / 115 / 13 | 407 / 123 / 13 | 399 / 122 / 13 | 391 / 130 / 13 |
| Object at `-O2`, shim | 417 / 120 / 6 | 408 / 129 / 6 | 400 / 128 / 6 | 392 / 136 / 6 |
| Object at `-O2`, shim, asm out | 418 / 125 / 0 | 409 / 134 / 0 | 401 / 133 / 0 | 393 / 141 / 0 |
| Windows target, syntax only, no shim | not run | 409 / 133 / 1 | not run | 393 / 140 / 1 |
| Windows target, syntax only, shim, asm out | not run | 409 / 134 / 0 | not run | 393 / 141 / 0 |

Clang has more files with warnings because of `-Wcast-align` (105 files on
US). x86-64 permits such a load, so this is not a hazard on that host.

The C standard (syntax only, shim, asm out):

| Standard | US, GCC | US, clang | Cause |
|---|---|---|---|
| gnu89 | 543 pass | 543 pass | |
| gnu99, gnu11, gnu17 | 1 fails | 543 pass | An argument of another pointer type: `src/main/80018218.c:74`, `MemCardCreateFile` (`0x8004CAC8`) |
| gnu23 | 2 fail | 1 fails | Also a call with arguments to `printf()`: `src/job/sm/800B8EF0.c:979` |

JP gives the same causes in the same files.

## 2. Errors, by cause

| Cause | Files | Example |
|---|---|---|
| MIPS instructions in an asm statement (GCC count) | 12 | `src/job/vs/800B06F4.c:51`, `gte_ldv3c` |
| MIPS register name `$12` in an asm statement | 1 | `src/job/vs/8009FCE0.c:153`, `gte_stszotz` |

The two rows are the same on both discs. These causes were looked for and
gave no error:

| Cause | Files | Note |
|---|---|---|
| `INCLUDE_ASM` in a C file | 0 | All game code is C. |
| Implicit `int`, implicit function declaration | 0 | |
| `register` variables | 0 | |
| GNU statement expression `({ })` | 1 | `src/job/vs/800C276C.c:109`, JP only. GCC and clang accept it. MSVC does not (not tested). |
| `__attribute__((aligned))` | 3 | GCC and clang accept it. |
| `long` | 0 | So LLP64 against LP64 changes no type. |

### Declarations that disagree

Each C file declares its own externs. One compile does not see the conflict,
but a shared header does. The tool compares the types by structure. Two
structs with other names and the same fields agree. An array with no first
bound agrees with an array that has one.

| | US functions | US objects | JP functions | JP objects |
|---|---|---|---|---|
| Distinct | 717 | 1,913 | 712 | 1,933 |
| Declared in two or more files | 440 | 695 | 435 | 696 |
| **Declarations disagree** | **134** | **269** | **133** | **265** |

On US, 44 of the 134 functions are library functions and 90 are game
functions. Of the 269 objects, 184 are in asm data and 85 are in BSS.

One symbol can be in more than one row:

| Functions: reason | US | JP | Example |
|---|---|---|---|
| Argument: pointer to another type | 62 | 62 | `Prologue_InitSprite` |
| Argument: integer width or sign | 36 | 35 | `Dlg_DrawPages` |
| **Argument: pointer against integer** | 28 | 28 | `Movie_Start` |
| Return: `void` against a value | 23 | 23 | `Movie_Stop` |
| Argument count | 16 | 17 | `Dlg_AnimateFace` |
| Return: other | 4 | 4 | `Mdec_GetStatus` |
| One declaration has no argument list | 3 | 3 | `Snd_ResumeXa` |

| Objects: reason | US | JP | Example |
|---|---|---|---|
| Struct against a plain type | 88 | 87 | `gPanelQuitFlags` |
| Pointer to another type | 48 | 47 | `gMdecStatusReg` |
| Signed against unsigned | 43 | 43 | `gMdecQuantPacket` |
| Struct against another struct | 39 | 39 | `gWeaponStats` |
| Array against one object, or other bounds | 31 | 29 | `D_800A8518` |
| Integer of another width | 20 | 20 | `gSave` |
| **Pointer against integer** | 6 | 6 | `D_80051938` |

The two "pointer against integer" rows are 64-bit defects. The caller cuts
the pointer to 32 bits, or reads half of it.

## 3. What compiles and is wrong on 64-bit

The counts are from the syntax tree of clang.

### Pointers and addresses

| Form | US files | US count | JP files | JP count | Example |
|---|---|---|---|---|---|
| RAM address as a pointer constant | 27 | 147 | 27 | 144 | `src/job/cm/8009D7D0.c:38` |
| RAM address as an integer constant | 26 | 75 | 26 | 75 | `src/job/cm/8009D7D0.c:44` |
| RAM address above 2 MB (`0x80600000`, `0x80700000`) | 5 | 11 | 5 | 11 | `src/main/80015DB8.c:62` |
| Scratchpad address | 6 | 12 | 6 | 12 | `src/job/vs/8009FCE0.c:895` |
| Hardware register address | 0 | 0 | 0 | 0 | |
| Pointer into the 24-bit address of a GPU packet | 10 | 43 | 10 | 43 | `src/job/sm/800A0040.c:413` |
| Pointer passed as a 32-bit argument | 8 | 28 | 8 | 28 | `src/job/dm/8009DD84.c:62` |
| Pointer to integer and back in one expression | 9 | 19 | 10 | 24 | `src/job/cm/8009D7D0.c:53` |
| Pointer in other integer arithmetic or a compare | 7 | 8 | 7 | 8 | `src/job/cm/8009D7D0.c:43` |
| Pointer stored in a 32-bit variable or field | 2 | 3 | 3 | 3 | `src/job/dm/800A8ECC.c:12` |
| Integer variable, field or call used as a pointer | 12 | 36 | 12 | 35 | `src/job/cm/8009D7D0.c:46` |

- 50 files have a PS1 address constant (245 constants on US, 242 on JP).
- 101 casts in 30 US files cut a pointer to 32 bits (106 in 31 JP files).
- No C file has the address of a hardware register. `JOB/DM.X` reads the MDEC
  and DMA registers through pointers in asm data (`gMdecStatusReg`,
  `gDmaEnableReg`), so those words need a seam too.
- No cast reads a pointer from raw bytes (`*(T **)(p + n)`), and no wait loop
  reads a variable that is not `volatile`. The tool looks for both.

### Struct layouts

| | US | JP |
|---|---|---|
| Struct and union types, counted in each file | 1,314 | 1,308 |
| With a pointer in them | 83, in 56 files | 81, in 54 files |
| With another size on x86-64 | 83 | 81 |
| Distinct names of these | 17 | 17 |

The 17 names are `GsCOORDINATE2`, `GsDOBJ2`, `GsIMAGE`, `GsOT`, `GsRVIEW2`
(library types), `OrderingTable`, `Struct_8005AC80`, `Struct_800EEE50`,
`D_8008D800_t`, `Unk8008D800`, `CardReq`, `E15Model`, `E6Obj`, `Info`, `Mesh`,
`Tbl8` and `Buf14`.

**A Windows trap.** One more type has another size with the Microsoft layout:
`GsOT_TAG` in `src/main/80012F08.c:3` and `src/main/80013844.c:3`. It has a
24-bit `u32` field and then an 8-bit `u8` field. It is 4 bytes on PS1 and
Linux, and 8 bytes on the Windows target. GCC for Windows uses the same
layout by default (**inferred**, not tested).

The tool computes each size itself. Clang gives the same size for all 1,314
US types and all 1,308 JP types that were compared, on both targets.

### Objects that hold pointers

These objects are not in C, and the C declares them with a pointer type (US):

| Where | Arrays of function pointers | Arrays of pointers | Structs with pointers | One pointer |
|---|---|---|---|---|
| asm data | 24 | 109 | 11 | 29 |
| BSS | 0 | 0 | 13 | 22 |

JP gives the same numbers, but for 28 single pointers in asm data.

### Other hazards

| Hazard | US files | US count | JP files | JP count | Example |
|---|---|---|---|---|---|
| Integer division by a variable | 26 | 150 | 26 | 150 | `src/job/cm/8009EFF0.c:61` |
| Shift by a variable | 8 | 26 | 8 | 27 | `src/job/sm/800ADDCC.c:31` |
| Access through another type (`-Wstrict-aliasing=2`) | 49 | 67 | 51 | 70 | `src/job/cm/800A0D18.c:117` |
| Read or write outside the declared object (`-Warray-bounds=2`) | 9 | 32 | 8 | 19 | `src/job/dm/800A35B4.c:480` |
| Local that can have no value (clang) | 1 | 1 | 0 | 0 | `src/job/sm/800CC338.c:100`, `k` |
| Read and write with no order (clang `-Wunsequenced`) | 0 | 0 | 1 | 2 | `src/job/sm/800B4E2C.c:122`, `row1` |
| Plain `char` | 40 | 238 | 40 | 238 | Signed on PS1 and on x86-64. |

- **Division.** The PS1 CPU does not stop when a divisor is 0. An x86-64 CPU
  does. How many of the 150 divisors can be 0 is not measured. 81 of the 150
  are in `src/job/vs/8009FCE0.c`.
- **Aliasing.** The compiler can use this rule to move a load. The flag
  `-fno-strict-aliasing` prevents it.
- **`k` in `800CC338.c`.** Only the first frame of the step sets `k`, and a
  later frame reads it (US arm). The PS1 compiler loads the constant at the
  start of the function (`build/us/src/job/sm/800CC338.s`, line 21), so the
  PS1 build is correct. A modern compiler makes no such promise. Corrected
  2026-12-25: `k` is gone ([`toolchain.md`](toolchain.md), section 9).
- **`v[8]` in `800D1F18.c`** (US line 710, JP line 315). The loop writes nine
  values into an array of eight. A comment in the file records it. On a host
  the ninth write goes to other stack memory.
- Clang also reports `otz` in `8009FCE0.c:925`. That is a result of "asm
  out", not a defect.
- `-Wshift-count-overflow`, `-Wshift-negative-value` and `-Wint-conversion`
  report nothing. `-Wformat` cannot report: no print function is known to
  the compiler by name.

## 4. What a link still needs

The tool compiles each file at `-O0` and reads the relocations of the object.
It finds the address of each name in the region maps in `config/`. All these
addresses are the same in the built ELF files (2,437 names on US, 2,387 on
JP).

| Group | US distinct | US calls | US other references | JP distinct | JP calls |
|---|---|---|---|---|---|
| **PsyQ library functions** | 171 | 1,680 | 0 | 171 | 1,621 |
| `memcpy` | 1 | 20 | 0 | 1 | 20 |
| **Objects in asm data** | 1,612 | 0 | 19,220 | 1,584 | 0 |
| Objects in BSS | 295 | 0 | 11,480 | 280 | 0 |
| Exe game functions that overlays call | 64 | 2,553 | 0 | 61 | 2,544 |
| Overlay memory that the exe uses | 2 | 5 | 3 | 2 | 5 |
| RAM outside every file | 4 | 0 | 6 | 4 | 0 |
| Hand-written asm functions | 1 | 1 | 0 | 1 | 1 |
| GTE operations of `include/gte.h` | 9 | 249 | 0 | 9 | 249 |

- "Distinct" counts addresses, not names. The C also calls `memcpy`, which
  had no address in `config/` at this commit.
- The four objects outside every file are `D_80160004`, `D_80160008`,
  `D_8016000C` and `D_801B0008`. They are fields of files that the game loads
  at a fixed address.
- The exe calls one overlay function, US `0x800B9644` (5 calls), and reads
  one overlay object, US `0x800EE5B8`.
- Of the two hand-written functions of `JOB/DM.X`, the C calls one, US
  `0x800A91DC`.
- No object refers to a soft-float helper. The host has the float
  instructions. Seven files have `float` or `double` in the text.
- [`sdk.md`](sdk.md) counts 185 library functions from the PS1 objects.
  That count includes the 14 float helpers. The call counts differ too,
  because the host compiler and the PS1 compiler do not write the same
  calls.

Library functions that each program calls (the same on both discs):

| exe | CM | DM | O1 | SM | TM | VM | VS |
|---|---|---|---|---|---|---|---|
| 130 | 9 | 37 | 3 | 26 | 12 | 12 | 47 |

The most used, by US address: `0x80035610` (398 references), `0x80035E30`
(181), `0x8004A140` (98), `0x80035440` (93) and `0x80035360` (71).

### Bytes that are not in C

From the splat configs. "Addresses" counts the words of asm data that splat
writes as a symbol. "Numbers" counts the words that are plain numbers in the
RAM range: each one can be an address that splat did not find.

| US program | asm `.rodata` | asm `.data` | BSS | Addresses | Numbers | Strings |
|---|---|---|---|---|---|---|
| exe (with the library) | 11,360 | 37,828 | 273,128 | 168 | 401 | 489 |
| CM | 40 | 27,204 | 0 | 4 | 0 | 3 |
| DM | 780 | 103,412 | 0 | 66 | 231 | 29 |
| O1 | 0 | 788 | 0 | 0 | 0 | 0 |
| SM | 7,772 | 198,280 | 0 | 559 | 247 | 48 |
| TM | 232 | 10,708 | 0 | 5 | 0 | 12 |
| VM | 232 | 11,296 | 0 | 5 | 0 | 12 |
| VS | 3,824 | 226,024 | 0 | 78 | 234 | 5 |
| **Total** | **24,240** | **615,540** | **273,128** | **885** | **1,113** | **598** |

JP has 26,844 bytes of asm `.rodata`, 537,348 of asm `.data` and 273,328 of
BSS. No US C file defines an object. One JP file does (10 bytes).

### Objects inside other objects

On US, 114 of 1,912 objects start inside another object that the C declares,
in 49 objects. 19 of them are inside `gSave`. On JP it is 119 of 1,869, in 44
objects. On PS1 the linker script puts each name at its address. A host
linker does not, so these names must become fields of one object.

### Names in two or more overlays

| | US | JP |
|---|---|---|
| Overlay functions and objects that the C names | 1,850 | 1,829 |
| Names that two or more overlays use for their own thing | 56 | 55 |
| Of these, functions with C in two or more overlays | 17 | 17 |
| The same, for all names in the built ELF files | 99 of 4,364 | 108 of 4,391 |
| Overlay functions with the name of an exe function | 0 | 0 |

The 17 functions are the card panels (`Card_`, 7 names), `Dlg_` (4), `Text_`
(2), `Dragon_DrawName`, `Gear_Level`, `Menu_DrawFrame` and
`NameEntry_Reset`. One program with all overlays needs a prefix or a module
for these 56 names, not for all 1,850. The overlays also share one range of
memory, and the exe uses two addresses in it. So a native build must know
which overlay is active.

## 5. Settings and forms for the old compiler

| Makefile list | US files | JP files | On a host |
|---|---|---|---|
| `CDK_FILES`, `GCC272_FILES`, `GCC281_FILES` | 6, 7, 0 | 0, 7, 7 | No effect. They select the PS1 compiler. |
| `NOSPLIT_FILES` | 4 | 4 | No effect. It is a form of address load. |
| `REORDER_FILES` | 4 | 4 | No effect. It fills delay slots. |
| `EXPANDDIV_FILES` | 1 | 1 | It has a meaning: `src/main/80051090.c` stops at a division by 0. All other files do not (section 3). |

The third column is **inferred** from what each setting does
([`toolchain.md`](toolchain.md)). The JP `GCC281_FILES` include the four
`NOSPLIT_FILES`.

| Form in the C | Files | Count | On a host |
|---|---|---|---|
| `REFACTOR(count)` | 25 | 59 | No effect. |
| `REFACTOR(weight)` | 27 | 36 | No effect, but some are dead statements that give warnings. |
| `REFACTOR(layout)` | 3 | 3 | No effect. |
| `REFACTOR(volatile)` | 1 | 1 | No effect on the result. |
| `while (0)` | 20 | 34 | No effect. |

These counts are of the source text, with the arms of both discs. That a
form has no effect is **inferred** from its kind
([`refactor-targets.md`](refactor-targets.md)). No test ran the objects.

## What the spike does not measure

- **Behavior.** No object ran.
- **The link.** The groups in section 4 come from relocations.
- **The GTE.** The shim removes it. Its results and its rounding are open.
- **Data files from the disc**: byte order, alignment, and pointers or
  offsets in them.
- **Timing**: frame rate, interrupts and callbacks from the library.
- **Sizes written as numbers.** A call that clears `0x24` bytes is wrong if
  the struct grows. The tool does not find it.
- **Arrays that run into the next object**, when the C gives no bound.
- **The semantics of the 171 library functions**, and which of them the
  platform layer can leave out.
- **MSVC.** Only clang with the Windows target was used.

## Work for phase 5

In order of size, from the US numbers. The order is **inferred**.

1. **Move the data from asm to C.** 1,612 objects, 639,780 bytes, 885 address
   words and up to 1,113 more. The bytes are game data, so they cannot be in
   git (CLAUDE.md, rule 1). The build must take them from the player's disc.
2. **Give each symbol one declaration, in shared headers.** 134 of 440 shared
   functions and 269 of 695 shared objects disagree. The 34 "pointer against
   integer" cases come first. This also puts the 114 inner objects into their
   49 outer objects.
3. **Write the platform layer.** 171 library functions with 1,680 calls, and
   `memcpy`. The exe alone uses 130 of them.
4. **Put PS1 addresses behind one macro.** 245 constants in 50 files, and the
   hardware-register pointers in the data of `JOB/DM.X`.
5. **Remove the pointer-size assumptions.** 101 casts in 30 files, 36 integers
   used as pointers in 12 files, and 17 struct types. One packet-link macro
   fixes 43 of the casts. `GsOT_TAG` needs a fix for Windows.
6. **Replace the GTE assembly.** 13 files: 249 uses of 9 macros, and 11 asm
   statements in 6 of the files.
7. **Examine the undefined behavior.** 150 divisions, `k` in `800CC338.c`,
   `v[8]` in `800D1F18.c`, and 32 accesses outside a declared object.
   `-fno-strict-aliasing` covers the 67 aliasing warnings.
8. **Separate the overlays.** 56 names collide, and 17 of them are functions.
